#pragma once

#include "..\app\app_types.h"
#include "..\types.h"
#include "..\format_ogf\ogf_verts.h"
#include "..\render.h"

// Источники шейдеров для 2D-вьюпорта UV Viewer (встроены в код, чтобы не зависеть от копирования файлов)
static const char* uv_vs_source =
    "#version 460 core\n"
    "layout (location = 0) in vec2 Position;\n"
    "layout (location = 1) in vec2 TexCoord;\n"
    "uniform mat4 mvp;\n"
    "out vec2 TexCoord0;\n"
    "void main() {\n"
    "    gl_Position = mvp * vec4(Position, 0.0, 1.0);\n"
    "    TexCoord0 = TexCoord;\n"
    "}\n";

static const char* uv_fs_source =
    "#version 460 core\n"
    "in vec2 TexCoord0;\n"
    "out vec4 FragColor;\n"
    "uniform sampler2D texSampler;\n"
    "uniform bool useTexture;\n"
    "uniform vec3 solidColor;\n"
    "void main() {\n"
    "    if (useTexture) {\n"
    "        FragColor = vec4(texture(texSampler, TexCoord0).rgb, 1.0);\n"
    "    } else {\n"
    "        FragColor = vec4(solidColor, 1.0);\n"
    "    }\n"
    "}\n";

// Состояние камеры 2D-вьюпорта и OpenGL-ресурсов UV Viewer
static int      uv_selected_visual      = 0;
static bool     uv_repeat               = false;  // Повторять текстуру за пределами квадрата 0..1
static float    uv_zoom                 = 1.0f;   // Коэффициент масштабирования (1.0 — вписанный квадрат UV)
static float    uv_pan_u                = 0.5f;   // U-координата в центре вьюпорта
static float    uv_pan_v                = 0.5f;   // V-координата в центре вьюпорта

static GLuint   uv_program              = 0;
static GLint    uv_mvp_loc              = -1;
static GLint    uv_use_texture_loc      = -1;
static GLint    uv_solid_color_loc      = -1;

static GLuint   uv_fbo                  = 0;
static GLuint   uv_fbo_tex              = 0;
static int      uv_fbo_width            = 0;
static int      uv_fbo_height           = 0;

static GLuint   uv_quad_vao             = 0;
static GLuint   uv_quad_vbo             = 0;
static GLuint   uv_repeat_vao           = 0;
static GLuint   uv_repeat_vbo           = 0;
static GLuint   uv_grid_vao             = 0;
static GLuint   uv_grid_vbo             = 0;
static GLuint   uv_wire_vao             = 0;
static GLuint   uv_wire_vbo             = 0;

static int      uv_wire_cached_visual   = -1;
static GLuint   uv_wire_cached_tex      = 0;
static const void* uv_wire_cached_verts = NULL;
static uint32_t uv_wire_vertices_count  = 0;

static int      uv_cam_visual           = -1;
static GLuint   uv_cam_tex              = 0;
static const void* uv_cam_verts         = NULL;

// Базовый видимый диапазон UV по вертикали при zoom = 1 (чтобы квадрат 0..1 помещался с небольшим запасом)
#define UV_BASE_SPAN 1.25f

// Компиляция и линковка шейдерной программы UV Viewer
static GLuint uv_compile_program(void) {

    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &uv_vs_source, NULL);
    glCompileShader(vs);

    GLint success = 0;
    glGetShaderiv(vs, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[1024];
        glGetShaderInfoLog(vs, sizeof(log), NULL, log);
        fprintf(stderr, "UV Viewer VS error: %s\n", log);
        glDeleteShader(vs);
        return 0;
    }

    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &uv_fs_source, NULL);
    glCompileShader(fs);

    glGetShaderiv(fs, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[1024];
        glGetShaderInfoLog(fs, sizeof(log), NULL, log);
        fprintf(stderr, "UV Viewer FS error: %s\n", log);
        glDeleteShader(vs);
        glDeleteShader(fs);
        return 0;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    glDeleteShader(vs);
    glDeleteShader(fs);

    if (!success) {
        char log[1024];
        glGetProgramInfoLog(program, sizeof(log), NULL, log);
        fprintf(stderr, "UV Viewer link error: %s\n", log);
        glDeleteProgram(program);
        return 0;
    }

    return program;

}

// Однократная инициализация OpenGL-ресурсов UV Viewer
static void uv_init_gl_resources(void) {

    if (uv_program != 0) {
        return;
    }

    uv_program = uv_compile_program();
    if (uv_program == 0) {
        return;
    }

    uv_mvp_loc         = glGetUniformLocation(uv_program, "mvp");
    uv_use_texture_loc = glGetUniformLocation(uv_program, "useTexture");
    uv_solid_color_loc = glGetUniformLocation(uv_program, "solidColor");

    // Сохранить привязки, которые будут использоваться при инициализации
    GLint prev_fbo, prev_vao, prev_vbo, prev_tex, prev_active_tex, prev_program;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prev_fbo);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &prev_vao);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &prev_vbo);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev_tex);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &prev_active_tex);
    glGetIntegerv(GL_CURRENT_PROGRAM, &prev_program);

    glUseProgram(uv_program);
    glUniform1i(glGetUniformLocation(uv_program, "texSampler"), 0);

    // Динамический квад текстуры (размеры зависят от соотношения сторон текстуры)
    glGenVertexArrays(1, &uv_quad_vao);
    glGenBuffers(1, &uv_quad_vbo);
    glBindVertexArray(uv_quad_vao);
    glBindBuffer(GL_ARRAY_BUFFER, uv_quad_vbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 16, (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 16, (void*)8);

    // Динамический квад для режима Repeat (покрывает весь видимый UV-диапазон)
    glGenVertexArrays(1, &uv_repeat_vao);
    glGenBuffers(1, &uv_repeat_vbo);
    glBindVertexArray(uv_repeat_vao);
    glBindBuffer(GL_ARRAY_BUFFER, uv_repeat_vbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 16, (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 16, (void*)8);

    // Динамический буфер линий сетки (только позиции x,y)
    glGenVertexArrays(1, &uv_grid_vao);
    glGenBuffers(1, &uv_grid_vbo);
    glBindVertexArray(uv_grid_vao);
    glBindBuffer(GL_ARRAY_BUFFER, uv_grid_vbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8, (void*)0);

    // Динамический буфер UV-рёбер выбранного визуала (только позиции x,y)
    glGenVertexArrays(1, &uv_wire_vao);
    glGenBuffers(1, &uv_wire_vbo);
    glBindVertexArray(uv_wire_vao);
    glBindBuffer(GL_ARRAY_BUFFER, uv_wire_vbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8, (void*)0);

    // FBO с цветовой текстурой (размер обновляется при ресайзе окна)
    glGenFramebuffers(1, &uv_fbo);
    glGenTextures(1, &uv_fbo_tex);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, uv_fbo_tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glBindFramebuffer(GL_FRAMEBUFFER, uv_fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, uv_fbo_tex, 0);

    // Восстановить прежние привязки
    glBindFramebuffer(GL_FRAMEBUFFER, prev_fbo);
    glBindVertexArray(prev_vao);
    glBindBuffer(GL_ARRAY_BUFFER, prev_vbo);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, prev_tex);
    glActiveTexture(prev_active_tex);
    glUseProgram(prev_program);

}

// Получить UV-координаты вершины меша по её индексу
static void get_vertex_uv(OgfVerts * verts, uint32_t index, float * u, float * v) {

    if (verts->format == FVF_1L_SOC || verts->format == FVF_1L_CSCOP) {
        *u = verts->verts_1_link[index].tex_u;
        *v = verts->verts_1_link[index].tex_v;
    } else if (verts->format == FVF_2L_SOC || verts->format == FVF_2L_CSCOP) {
        *u = verts->verts_2_link[index].tex_u;
        *v = verts->verts_2_link[index].tex_v;
    } else if (verts->format == FVF_3L_CSCOP) {
        *u = verts->verts_3_link[index].tex_u;
        *v = verts->verts_3_link[index].tex_v;
    } else if (verts->format == FVF_4L_CSCOP) {
        *u = verts->verts_4_link[index].tex_u;
        *v = verts->verts_4_link[index].tex_v;
    } else {
        *u = verts->verts_static[index].tex_u;
        *v = verts->verts_static[index].tex_v;
    }

}

// Обновить буфер UV-рёбер для выбранного визуала (если изменился визуал или его текстура)
static void uv_update_wireframe(OgfChild * child, int visual_index, GLuint cur_tex, float rect_w, float rect_h) {

    const void * verts_key = (child != NULL) ? (const void*)child->verts : NULL;

    if (uv_wire_cached_visual == visual_index && uv_wire_cached_tex == cur_tex && uv_wire_cached_verts == verts_key) {
        return;
    }

    uv_wire_cached_visual  = -1;
    uv_wire_cached_tex     = 0;
    uv_wire_cached_verts   = NULL;
    uv_wire_vertices_count = 0;

    if (child == NULL || child->verts == NULL || child->indices == NULL || child->indices->count == 0) {
        return;
    }

    OgfIndices * ind = child->indices;

    // На каждый индекс добавляем 2 вершины: (текущий, следующий) -> по 2 вершины на индекс
    uint32_t out_verts_count = ind->count * 2;
    float * line_uvs = malloc(sizeof(float) * 2 * (size_t)out_verts_count);

    uint32_t write_idx = 0;
    for (uint32_t i = 0; i < ind->count; i += 3) {

        uint32_t i0 = ind->indices[i];
        uint32_t i1 = (i + 1 < ind->count) ? ind->indices[i + 1] : i0;
        uint32_t i2 = (i + 2 < ind->count) ? ind->indices[i + 2] : i1;

        // Три стороны треугольника: (i0,i1), (i1,i2), (i2,i0)
        uint32_t edges[6] = { i0, i1, i1, i2, i2, i0 };

        for (int e = 0; e < 6; e++) {
            float u = 0.0f, v = 0.0f;
            get_vertex_uv(child->verts, edges[e], &u, &v);
            // Перевод UV в плоскость текстуры с учётом её пропорций (v=0 сверху -> y = (1 - v) * rect_h)
            line_uvs[write_idx++] = u * rect_w;
            line_uvs[write_idx++] = (1.0f - v) * rect_h;
        }

    }

    glBindVertexArray(uv_wire_vao);
    glBindBuffer(GL_ARRAY_BUFFER, uv_wire_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * write_idx, line_uvs, GL_DYNAMIC_DRAW);

    free(line_uvs);

    uv_wire_cached_visual  = visual_index;
    uv_wire_cached_tex     = cur_tex;
    uv_wire_cached_verts   = verts_key;
    uv_wire_vertices_count = write_idx / 2;

}

// Нарисовать пачку линий из плоских координат (u,v)
static void uv_draw_lines(const float * coords, uint32_t floats_count, const float color[3]) {

    if (floats_count == 0) {
        return;
    }

    glUniform1i(uv_use_texture_loc, 0);
    glUniform3f(uv_solid_color_loc, color[0], color[1], color[2]);

    glBindVertexArray(uv_grid_vao);
    glBindBuffer(GL_ARRAY_BUFFER, uv_grid_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * (size_t)floats_count, coords, GL_STREAM_DRAW);
    glDrawArrays(GL_LINES, 0, floats_count / 2);

}

// Изменить размер цветовой текстуры FBO под размер вьюпорта
static void uv_resize_fbo(int width, int height) {

    if (width < 1) width = 1;
    if (height < 1) height = 1;

    if (uv_fbo_width == width && uv_fbo_height == height) {
        return;
    }

    GLint prev_fbo, prev_tex, prev_active_tex;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prev_fbo);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev_tex);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &prev_active_tex);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, uv_fbo_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);

    glBindFramebuffer(GL_FRAMEBUFFER, uv_fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, uv_fbo_tex, 0);

    glBindFramebuffer(GL_FRAMEBUFFER, prev_fbo);
    glBindTexture(GL_TEXTURE_2D, prev_tex);
    glActiveTexture(prev_active_tex);

    uv_fbo_width  = width;
    uv_fbo_height = height;

}

// Отрисовать содержимое UV-вьюпорта в FBO
static void uv_render_to_fbo(Application * app, int visual_index, int width, int height) {

    RenderContext * render_ctx = &app->render_ctx;
    OgfFile * ogf = (OgfFile*) app->file;
    OgfChild * child = &ogf->children[visual_index];

    // Сохранить текущее состояние OpenGL (сначала переключимся на текстурный юнит 0, который используем)
    GLint prev_viewport[4];
    GLint prev_program, prev_fbo, prev_vao, prev_vbo, prev_tex, prev_active_tex;
    glGetIntegerv(GL_VIEWPORT, prev_viewport);
    glGetIntegerv(GL_CURRENT_PROGRAM, &prev_program);
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prev_fbo);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &prev_vao);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &prev_vbo);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &prev_active_tex);
    glActiveTexture(GL_TEXTURE0);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev_tex);

    // Получить пиксельные размеры текстуры уровня 0 и вычислить размеры её прямоугольника в плоскости вьюпорта
    GLuint cur_tex = (render_ctx->textures != NULL) ? render_ctx->textures[visual_index] : 0;
    GLint tex_px_w = 0, tex_px_h = 0;
    if (cur_tex != 0) {
        glBindTexture(GL_TEXTURE_2D, cur_tex);
        glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &tex_px_w);
        glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &tex_px_h);
    }

    float rect_w = 1.0f, rect_h = 1.0f;
    if (tex_px_w > 0 && tex_px_h > 0) {
        float max_side = (tex_px_w > tex_px_h) ? (float)tex_px_w : (float)tex_px_h;
        rect_w = (float)tex_px_w / max_side;
        rect_h = (float)tex_px_h / max_side;
    }

    // При смене визуала, модели или текстуры центрируем вид на прямоугольнике текстуры и сбрасываем масштаб
    if (uv_cam_visual != visual_index || uv_cam_tex != cur_tex || uv_cam_verts != (const void*)child->verts) {
        uv_pan_u = rect_w * 0.5f;
        uv_pan_v = rect_h * 0.5f;
        uv_zoom  = 1.0f;
        uv_cam_visual = visual_index;
        uv_cam_tex    = cur_tex;
        uv_cam_verts  = (const void*)child->verts;
    }

    // Видимые границы вьюпорта (1 единица по X и 1 единица по Y имеют одинаковый размер в пикселях экрана)
    float visible_h = UV_BASE_SPAN / uv_zoom;
    float visible_w = visible_h * ((float)width / (float)height);
    float left   = uv_pan_u - visible_w * 0.5f;
    float right  = uv_pan_u + visible_w * 0.5f;
    float bottom = uv_pan_v - visible_h * 0.5f;
    float top    = uv_pan_v + visible_h * 0.5f;

    GLboolean depth_was_on   = glIsEnabled(GL_DEPTH_TEST);
    GLboolean cull_was_on    = glIsEnabled(GL_CULL_FACE);
    GLboolean blend_was_on   = glIsEnabled(GL_BLEND);
    GLboolean scissor_was_on = glIsEnabled(GL_SCISSOR_TEST);

    // Настроить состояние для 2D-отрисовки в FBO
    glBindFramebuffer(GL_FRAMEBUFFER, uv_fbo);
    glViewport(0, 0, width, height);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    glDisable(GL_SCISSOR_TEST);

    glClearColor(0.16f, 0.16f, 0.16f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(uv_program);

    mat4 mvp;
    glm_ortho(left, right, bottom, top, -1.0f, 1.0f, mvp);
    glUniformMatrix4fv(uv_mvp_loc, 1, GL_FALSE, (const GLfloat*)mvp);

    // 1. Координатная сетка: размер ячейки равен размеру прямоугольника текстуры (rect_w x rect_h), вне этого прямоугольника
    int u_min = (int)ceilf(left / rect_w);
    int u_max = (int)floorf(right / rect_w);
    int v_min = (int)ceilf(bottom / rect_h);
    int v_max = (int)floorf(top / rect_h);

    // Верхний предел количества линий на случай сильного отдаления
    if (u_max - u_min > 2048) u_max = u_min + 2048;
    if (v_max - v_min > 2048) v_max = v_min + 2048;

    size_t u_count = (u_max >= u_min) ? (size_t)(u_max - u_min + 1) : 0;
    size_t v_count = (v_max >= v_min) ? (size_t)(v_max - v_min + 1) : 0;

    size_t max_coords = (u_count * 8 + v_count * 8) + 64;
    float * grid_coords = malloc(sizeof(float) * max_coords);
    size_t g = 0;

    for (int k = u_min; k <= u_max; k++) {
        float x = (float)k * rect_w;
        if (x >= 0.0f && x <= rect_w) {
            if (bottom < 0.0f) { grid_coords[g++] = x; grid_coords[g++] = bottom; grid_coords[g++] = x; grid_coords[g++] = 0.0f; }
            if (top > rect_h)  { grid_coords[g++] = x; grid_coords[g++] = rect_h; grid_coords[g++] = x; grid_coords[g++] = top; }
        } else {
            grid_coords[g++] = x; grid_coords[g++] = bottom;
            grid_coords[g++] = x; grid_coords[g++] = top;
        }
    }

    for (int m = v_min; m <= v_max; m++) {
        float y = (float)m * rect_h;
        if (y >= 0.0f && y <= rect_h) {
            if (left < 0.0f)    { grid_coords[g++] = left;   grid_coords[g++] = y; grid_coords[g++] = 0.0f;  grid_coords[g++] = y; }
            if (right > rect_w) { grid_coords[g++] = rect_w; grid_coords[g++] = y; grid_coords[g++] = right; grid_coords[g++] = y; }
        } else {
            grid_coords[g++] = left;  grid_coords[g++] = y;
            grid_coords[g++] = right; grid_coords[g++] = y;
        }
    }

    const float grid_color[3] = { 0.35f, 0.35f, 0.35f };
    uv_draw_lines(grid_coords, (uint32_t)g, grid_color);
    free(grid_coords);

    // 2. Текстура выбранного визуала: в прямоугольнике своих пропорций (rect_w x rect_h) или с повтором на всё поле
    if (cur_tex != 0) {

        glUniform1i(uv_use_texture_loc, 1);
        glBindTexture(GL_TEXTURE_2D, cur_tex);

        if (uv_repeat) {

            // Гарантировать режим повторения текстуры за пределами прямоугольника
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

            // Один квад на весь видимый диапазон: UV масштабированы под размер плитки (rect_w x rect_h)
            float repeat_quad[] = {
                left,  bottom, left / rect_w,  (rect_h - bottom) / rect_h,
                right, bottom, right / rect_w, (rect_h - bottom) / rect_h,
                right, top,    right / rect_w, (rect_h - top) / rect_h,
                left,  bottom, left / rect_w,  (rect_h - bottom) / rect_h,
                right, top,    right / rect_w, (rect_h - top) / rect_h,
                left,  top,    left / rect_w,  (rect_h - top) / rect_h
            };

            glBindVertexArray(uv_repeat_vao);
            glBindBuffer(GL_ARRAY_BUFFER, uv_repeat_vbo);
            glBufferData(GL_ARRAY_BUFFER, sizeof(repeat_quad), repeat_quad, GL_STREAM_DRAW);
            glDrawArrays(GL_TRIANGLES, 0, 6);

        } else {

            // Прямоугольник с пропорциями текстуры — изображение не искажается
            float base_quad[] = {
                0.0f,   0.0f,   0.0f, 1.0f,
                rect_w, 0.0f,   1.0f, 1.0f,
                rect_w, rect_h, 1.0f, 0.0f,
                0.0f,   0.0f,   0.0f, 1.0f,
                rect_w, rect_h, 1.0f, 0.0f,
                0.0f,   rect_h, 0.0f, 0.0f
            };

            glBindVertexArray(uv_quad_vao);
            glBindBuffer(GL_ARRAY_BUFFER, uv_quad_vbo);
            glBufferData(GL_ARRAY_BUFFER, sizeof(base_quad), base_quad, GL_STREAM_DRAW);
            glDrawArrays(GL_TRIANGLES, 0, 6);

        }

    }

    // Рамка прямоугольника текстуры поверх текстуры и сетки
    const float border_coords[16] = {
        0.0f,   0.0f,   rect_w, 0.0f,
        rect_w, 0.0f,   rect_w, rect_h,
        rect_w, rect_h, 0.0f,   rect_h,
        0.0f,   rect_h, 0.0f,   0.0f
    };
    const float border_color[3] = { 0.6f, 0.6f, 0.6f };
    uv_draw_lines(border_coords, 16, border_color);

    // 3. UV-координаты (рёбра треугольников) только выбранного визуала, в тех же пропорциях текстуры
    uv_update_wireframe(child, uv_selected_visual, cur_tex, rect_w, rect_h);

    if (uv_wire_vertices_count > 0) {
        const float uv_color[3] = { 0.2f, 1.0f, 0.35f };
        glUniform1i(uv_use_texture_loc, 0);
        glUniform3f(uv_solid_color_loc, uv_color[0], uv_color[1], uv_color[2]);
        glBindVertexArray(uv_wire_vao);
        glDrawArrays(GL_LINES, 0, uv_wire_vertices_count);
    }

    // Восстановить состояние OpenGL
    glBindFramebuffer(GL_FRAMEBUFFER, prev_fbo);
    glViewport(prev_viewport[0], prev_viewport[1], prev_viewport[2], prev_viewport[3]);
    glUseProgram(prev_program);
    glBindVertexArray(prev_vao);
    glBindBuffer(GL_ARRAY_BUFFER, prev_vbo);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, prev_tex);
    glActiveTexture(prev_active_tex);

    if (depth_was_on)   glEnable(GL_DEPTH_TEST);   else glDisable(GL_DEPTH_TEST);
    if (cull_was_on)    glEnable(GL_CULL_FACE);    else glDisable(GL_CULL_FACE);
    if (blend_was_on)   glEnable(GL_BLEND);        else glDisable(GL_BLEND);
    if (scissor_was_on) glEnable(GL_SCISSOR_TEST); else glDisable(GL_SCISSOR_TEST);

}

// Освободить ресурсы OpenGL окна UV Viewer (вызывается при завершении программы)
void clear_uv_viewer_gl_data(void) {

    if (uv_fbo)     { glDeleteFramebuffers(1, &uv_fbo); uv_fbo = 0; }
    if (uv_fbo_tex) { glDeleteTextures(1, &uv_fbo_tex); uv_fbo_tex = 0; }

    if (uv_quad_vao)  { glDeleteVertexArrays(1, &uv_quad_vao); uv_quad_vao = 0; }
    if (uv_repeat_vao){ glDeleteVertexArrays(1, &uv_repeat_vao); uv_repeat_vao = 0; }
    if (uv_grid_vao)  { glDeleteVertexArrays(1, &uv_grid_vao); uv_grid_vao = 0; }
    if (uv_wire_vao)  { glDeleteVertexArrays(1, &uv_wire_vao); uv_wire_vao = 0; }

    if (uv_quad_vbo)  { glDeleteBuffers(1, &uv_quad_vbo); uv_quad_vbo = 0; }
    if (uv_repeat_vbo){ glDeleteBuffers(1, &uv_repeat_vbo); uv_repeat_vbo = 0; }
    if (uv_grid_vbo)  { glDeleteBuffers(1, &uv_grid_vbo); uv_grid_vbo = 0; }
    if (uv_wire_vbo)  { glDeleteBuffers(1, &uv_wire_vbo); uv_wire_vbo = 0; }

    if (uv_program)   { glDeleteProgram(uv_program); uv_program = 0; }

    uv_fbo_width = 0;
    uv_fbo_height = 0;
    uv_wire_cached_visual = -1;
    uv_wire_cached_tex = 0;
    uv_wire_cached_verts = NULL;
    uv_wire_vertices_count = 0;
    uv_cam_visual = -1;
    uv_cam_tex = 0;
    uv_cam_verts = NULL;

}

// Рисовать плавающее ImGui-окно UV Viewer
void draw_uv_viewer(Application * app) {

    if (!show_uv_viewer_window) {
        return;
    }

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){520.0f, 580.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("UV Viewer", &show_uv_viewer_window, ImGuiWindowFlags_None)) {

        if (app->file_type != FILE_OGF || app->file == NULL) {
            igText("No OGF file opened");
        } else {

            OgfFile * ogf = (OgfFile*) app->file;

            if (ogf->children_count == 0) {
                igText("Model has no visuals");
            } else {

                // Ограничить выбранный индекс допустимыми значениями
                if (uv_selected_visual < 0 || uv_selected_visual >= (int)ogf->children_count) {
                    uv_selected_visual = 0;
                }

                // Выпадающий список выбора визуала
                char preview[32];
                snprintf(preview, sizeof(preview), "visual_%d", uv_selected_visual);

                if (igBeginCombo("Visual", preview, ImGuiComboFlags_None)) {
                    for (uint32_t i = 0; i < ogf->children_count; i++) {
                        char item_label[32];
                        snprintf(item_label, sizeof(item_label), "visual_%d", i);

                        bool is_selected = (uv_selected_visual == (int)i);
                        if (igSelectable_Bool(item_label, is_selected, ImGuiSelectableFlags_None, (ImVec2){0, 0})) {
                            uv_selected_visual = (int)i;
                        }
                        if (is_selected) {
                            igSetItemDefaultFocus();
                        }
                    }
                    igEndCombo();
                }

                // Галочка повторения текстуры за пределами квадрата 0.0 - 1.0
                igCheckbox("Repeat", &uv_repeat);

                // Размер оставшейся области под OpenGL-вьюпорт
                ImVec2 avail = igGetContentRegionAvail();
                int view_w = (int)avail.x;
                int view_h = (int)avail.y;
                if (view_w < 32) view_w = 32;
                if (view_h < 32) view_h = 32;

                uv_init_gl_resources();

                if (uv_program != 0) {

                    uv_resize_fbo(view_w, view_h);

                    // Невидимая кнопка-холст для перехвата мыши над вьюпортом
                    igInvisibleButton("##uv_viewer_canvas", (ImVec2){(float)view_w, (float)view_h}, ImGuiButtonFlags_None);

                    bool hovered = igIsItemHovered(ImGuiHoveredFlags_None);
                    ImGuiIO * io = igGetIO_Nil();

                    // Масштаб колесом мыши при наведении на вьюпорт
                    if (hovered && io->MouseWheel != 0.0f) {
                        uv_zoom *= powf(1.1f, io->MouseWheel);
                        if (uv_zoom < 0.05f)  uv_zoom = 0.05f;
                        if (uv_zoom > 200.0f) uv_zoom = 200.0f;
                    }

                    // Перемещение вида с зажатой ЛКМ
                    if (igIsItemActive() && io->MouseDown[ImGuiMouseButton_Left]) {
                        float visible_h = UV_BASE_SPAN / uv_zoom;
                        float px_per_uv = (float)view_h / visible_h;
                        uv_pan_u -= io->MouseDelta.x / px_per_uv;
                        uv_pan_v += io->MouseDelta.y / px_per_uv;
                    }

                    uv_render_to_fbo(app, uv_selected_visual, view_w, view_h);

                    // Вывести текстуру FBO в окно (UV перевёрнуты по вертикали под экранные координаты)
                    ImDrawList * draw_list = igGetWindowDrawList();
                    ImVec2 p_min = igGetItemRectMin();
                    ImVec2 p_max = { p_min.x + (float)view_w, p_min.y + (float)view_h };
                    ImTextureRef_c tex_ref = { NULL, (ImTextureID)(uintptr_t)uv_fbo_tex };
                    ImU32 white = igColorConvertFloat4ToU32((ImVec4){1.0f, 1.0f, 1.0f, 1.0f});

                    ImDrawList_AddImage(draw_list, tex_ref, p_min, p_max, (ImVec2){0.0f, 1.0f}, (ImVec2){1.0f, 0.0f}, white);

                } else {
                    igText("Failed to initialize UV Viewer shader");
                }

            }
        }

    }

    igEnd();

}
