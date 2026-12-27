#pragma once

void set_overlay_settings(Application * app) {

    // Контекст наложений
    OverlayContext * overlay_ctx = &app->overlay_ctx;

    // Количество клеток сетки в одну сторону (положительную/отрицательную).
    // Всего клеток будет в два раза больше.
    overlay_ctx->grid_steps     = 10;

    // Размер клетки
    overlay_ctx->grid_size      = 1.0f;

    // Размер точек
    overlay_ctx->point_size     = 3.0f;

    // Толщина линий рёбер
    overlay_ctx->edge_width     = 1.0f;

    // Длина линий нормалей
    overlay_ctx->normal_length  = 0.1f;

    // Толщина линий нормалей
    overlay_ctx->normal_width   = 1.0f;

    // Длина и толщина линий тангенсов
    overlay_ctx->tangent_length = 0.1f;
    overlay_ctx->tangent_width  = 1.0f;

    // Длина и толщина линий битангенсов
    overlay_ctx->bitangent_length = 0.1f;
    overlay_ctx->bitangent_width  = 1.0f;

    // Отображать полигоны
    overlay_ctx->draw_faces     = true;

    // Отображать рёбра
    overlay_ctx->draw_edges     = false;

    // Отображать точки
    overlay_ctx->draw_points    = false;

    // Отображать нормали, тангенсы и битангенсы вершин
    overlay_ctx->draw_normals     = false;
    overlay_ctx->draw_tangents    = false;
    overlay_ctx->draw_bitangents  = false;

    // Отображать ограничивающие коробки
    overlay_ctx->draw_bbox      = false;

    // Отображать координатную сетку
    overlay_ctx->draw_grid      = true;

    // Отображать положительные и отрицательные части осей X/Y/Z
    overlay_ctx->draw_axis_x_pos = true;
    overlay_ctx->draw_axis_x_neg = true;
    overlay_ctx->draw_axis_y_pos = true;
    overlay_ctx->draw_axis_y_neg = true;
    overlay_ctx->draw_axis_z_pos = true;
    overlay_ctx->draw_axis_z_neg = true;

    // Отображать центр навигации
    overlay_ctx->draw_navigation_center    = false;

}
