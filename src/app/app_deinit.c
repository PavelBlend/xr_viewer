#pragma once

// Деинициализировать программу
void deinit_app(Application * app) {

    // Очистка буферов нормалей, тангенсов и битангенсов
    clear_vectors_gl_data(&app->overlay_ctx);

    // Очистка OpenGL данных
    clear_gl_data(&app->render_ctx);

    // Деинициализировать CImGUI
    c_im_gui_deinit();

    // Деинициализировать GLFW
    glfw_deinit(app);

}
