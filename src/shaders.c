#pragma once

#include "globals.c"

float fov = 67.5f;
float far_plane = 2000.0f;
float near_plane = 0.1f;

static void create_shader(GLuint ShaderProgram, const char* pShaderText, GLenum ShaderType, char* file_path) {

    GLuint ShaderObj = glCreateShader(ShaderType);

    if (ShaderObj == 0) {
        fprintf(stderr, "Error creating shader type %d\n", ShaderType);
        exit(0);
    }

    const GLchar* p[1];
    p[0] = pShaderText;
    glShaderSource(ShaderObj, 1, p, NULL);
    glCompileShader(ShaderObj);
    GLint success;
    glGetShaderiv(ShaderObj, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLchar InfoLog[1024];
        glGetShaderInfoLog(ShaderObj, 1024, NULL, InfoLog);
        fprintf(stderr, "Error compiling shader \"%s\", type %d: '%s'\n", file_path, ShaderType, InfoLog);
        exit(1);
    }

    glAttachShader(ShaderProgram, ShaderObj);
}

char* read_shader_file(char* exe_dir, char* file_name) {

    size_t abs_path_length = strlen(exe_dir) + strlen(file_name) + 1;
    char* abs_path = malloc(abs_path_length);

    size_t exe_len = strlen(exe_dir);
    size_t shader_len = strlen(file_name);

    // Копируем первую строку
    memcpy(abs_path, exe_dir, exe_len);

    // Копируем вторую строку сразу после первой
    memcpy(abs_path + exe_len, file_name, shader_len);

    // Добавляем завершающий нулевой символ
    abs_path[exe_len + shader_len] = 0;

    // printf("Load Shader: \"%s\"\n", abs_path);

    // Открыть файл
    FILE *file = fopen(abs_path, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Cannot open shader file '%s'\n", abs_path);
        exit(1);
    }

    // Определить размер файла
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Выделить память для хранения содержимого файла
    char *file_data = (char *) malloc(file_size + 1);
    if (file_data == NULL) {
        printf("Shader Memory Error");
        fclose(file);
        exit(1);
    }

    memset(file_data, 0, file_size + 1);

    // Чтение содержимого файла
    fread(file_data, 1, file_size, file);
    fclose(file);

    file_data[file_size] = 0;

    return file_data;
}

static void set_shader_matrices(GLFWwindow* window_glfw, GLuint ShaderProgram, GLuint ShaderProgramNav) {

    int width, height;
    glfwGetWindowSize(window_glfw, &width, &height);    // Получаем ширину и высоту окна

    float aspect;

    // Чтобы избежать деления на ноль, проверяем высоту и ширину
    if (height == 0 || width == 0) {
        aspect = 1.0f;  // Соотношение по умолчанию (квадратное окно)
    } else {
        aspect = (float)width / (float)height;    // 3D-вьюпорт занимает всю ширину окна
    }

    mat4 model;
    vec3 scale = {1.0, 1.0, -1.0};
    // Создаём единичную матрицу
    glm_mat4_identity(model);
    glm_scale(model, scale);

    // направление камеры (spherical coordinates)
    float rad_x = glm_rad(camera_angle_x);
    float rad_y = glm_rad(-camera_angle_y);

    vec3 up;
    if (cosf(rad_x) < 0.0f) {
        // камера перевёрнута
        up[0] = 0.0f;
        up[1] = -1.0f;
        up[2] = 0.0f;
    } else {
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
    }

    vec3 center = {pan_x, pan_y, pan_z};

    vec3 eye = {
        pan_x + zoom * cosf(rad_x) * sinf(rad_y),
        pan_y + zoom * sinf(rad_x),
        pan_z + zoom * cosf(rad_x) * cosf(rad_y)
    };

    mat4 view;
    glm_lookat(eye, center, up, view);

    // Матрица проекции
    mat4 projection;
    glm_perspective(glm_rad(fov), aspect, near_plane, far_plane, projection);

    GLint modelLoc = glGetUniformLocation(ShaderProgram, "model");
    GLint projLoc = glGetUniformLocation(ShaderProgram, "projection");
    GLint viewLoc = glGetUniformLocation(ShaderProgram, "view");

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, (const GLfloat*)model);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, (const GLfloat*)projection);
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, (const GLfloat*)view);

    // Использовать шейдерную программу
    glUseProgram(ShaderProgramNav);

    GLint modelLocNav = glGetUniformLocation(ShaderProgramNav, "model");
    GLint projLocNav = glGetUniformLocation(ShaderProgramNav, "projection");
    GLint viewLocNav = glGetUniformLocation(ShaderProgramNav, "view");

    glUniformMatrix4fv(modelLocNav, 1, GL_FALSE, (const GLfloat*)model);
    glUniformMatrix4fv(projLocNav, 1, GL_FALSE, (const GLfloat*)projection);
    glUniformMatrix4fv(viewLocNav, 1, GL_FALSE, (const GLfloat*)view);

    // Использовать шейдерную программу
    glUseProgram(ShaderProgram);

}

static GLuint compile_shaders(char* exe_dir, char* vs_file, char* fs_file, bool use_sampler) {

    // создать шейдерную программу
    GLuint ShaderProgram = glCreateProgram();

    if (ShaderProgram == 0) {
        printf("Error creating shader program\n");
        exit(1);
    }

    // прочитать шейдерный код из файлов
    char *vertex_shader   = read_shader_file(exe_dir, vs_file   );
    char *fragment_shader = read_shader_file(exe_dir, fs_file   );

    // создать шейдеры
    create_shader(ShaderProgram, vertex_shader,   GL_VERTEX_SHADER,   vs_file   );
    create_shader(ShaderProgram, fragment_shader, GL_FRAGMENT_SHADER, fs_file   );

    free(vertex_shader  );
    free(fragment_shader);

    // слинковать шейдерную программу
    GLint Success = 0;
    GLchar ErrorLog[1024] = { 0 };

    glLinkProgram(ShaderProgram);
    glGetProgramiv(ShaderProgram, GL_LINK_STATUS, &Success);
    if (Success == 0) {
        glGetProgramInfoLog(ShaderProgram, sizeof(ErrorLog), NULL, ErrorLog);
        fprintf(stderr, "Error linking shader program: '%s'\n", ErrorLog);
        exit(1);
    }

    // проверить шейдерную программу
    glValidateProgram(ShaderProgram);
    glGetProgramiv(ShaderProgram, GL_VALIDATE_STATUS, &Success);
    if (!Success) {
        glGetProgramInfoLog(ShaderProgram, sizeof(ErrorLog), NULL, ErrorLog);
        fprintf(stderr, "Invalid shader program: '%s'\n", ErrorLog);
        exit(1);
    }

    glUseProgram(ShaderProgram);

    if (use_sampler) {
        GLint gSampler = glGetUniformLocation(ShaderProgram, "gSampler");
        assert(gSampler != 0xFFFFFFFF);
        glUniform1i(gSampler, 0);
    }

    return ShaderProgram;

}

// Установить uniform переменные
void set_uniforms(Application * app) {
    app->render_ctx.useShadelessLoc     = glGetUniformLocation(app->render_ctx.ShaderProgram, "useShadeless");
    app->render_ctx.useTextureLoc       = glGetUniformLocation(app->render_ctx.ShaderProgram, "useTexture");
    app->render_ctx.useSmoothShadingLoc = glGetUniformLocation(app->render_ctx.ShaderProgram, "useSmoothShading");
    app->render_ctx.ambientLoc          = glGetUniformLocation(app->render_ctx.ShaderProgram, "ambient");
    app->render_ctx.solidColorLoc   = glGetUniformLocation(app->render_ctx.ShaderProgram, "solidColor");
    app->render_ctx.lightDirLoc     = glGetUniformLocation(app->render_ctx.ShaderProgram, "lightDir");
}

// Установить uniform переменные
void set_uniforms_nav(Application * app) {
    app->render_ctx.NavSolidColorLoc    = glGetUniformLocation(app->render_ctx.ShaderProgramNavCenter,  "solidColor"    );
    app->render_ctx.uniform_pan         = glGetUniformLocation(app->render_ctx.ShaderProgramNavCenter,  "pan"           );
    app->render_ctx.uniform_zoom        = glGetUniformLocation(app->render_ctx.ShaderProgramNavCenter,  "zoom"          );
}

// Загрузить шейдеры
void load_shaders(Application * app) {

    // Скомпилировать шейдеры
    app->render_ctx.ShaderProgram = compile_shaders(
        app->exe_dir,
        "shaders\\vertex_shader.glsl",
        "shaders\\fragment_shader.glsl",
        true
    );

    // Скомпилировать шейдеры для навигационного центра
    app->render_ctx.ShaderProgramNavCenter = compile_shaders(
        app->exe_dir,
        "shaders\\navigation_center_vs.glsl",
        "shaders\\navigation_center_fs.glsl",
        false
    );

    // Установить uniform переменные
    set_uniforms(app);

    // Установить uniform переменные для navigation center
    set_uniforms_nav(app);

}
