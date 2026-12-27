#pragma once

#include "..\app\app_types.h"

// Нарисовать строку таблицы с выбором цвета оси
static void axes_color_row(const char * label, float * color) {
    igTableNextRow(0, 0.0f);
    igTableSetColumnIndex(0);
    igText("%s", label);
    igTableSetColumnIndex(1);

    char id[64];
    snprintf(id, sizeof(id), "##%s", label);

    igColorEdit3(
        id,
        color,
        ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
    );
}

// Рисовать плавающее ImGui-окно Axes (настройки видимости и цветов осей X, Y, Z)
void draw_axes_window(Application * app) {

    if (!show_axes_window) {
        return;
    }

    RenderContext * render_ctx = &app->render_ctx;
    OverlayContext * overlay_ctx = &app->overlay_ctx;

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){300.0f, 420.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("Axes", &show_axes_window, ImGuiWindowFlags_None)) {

        // Панель Visible — видимость положительных и отрицательных частей осей
        if (igCollapsingHeader_TreeNodeFlags("Visible", ImGuiTreeNodeFlags_DefaultOpen)) {
            igCheckbox("Draw +X-Axis", &overlay_ctx->draw_axis_x_pos);
            igCheckbox("Draw -X-Axis", &overlay_ctx->draw_axis_x_neg);

            igCheckbox("Draw +Y-Axis", &overlay_ctx->draw_axis_y_pos);
            igCheckbox("Draw -Y-Axis", &overlay_ctx->draw_axis_y_neg);

            igCheckbox("Draw +Z-Axis", &overlay_ctx->draw_axis_z_pos);
            igCheckbox("Draw -Z-Axis", &overlay_ctx->draw_axis_z_neg);
        }

        // Панель Colors — цвета положительных и отрицательных частей осей
        if (igCollapsingHeader_TreeNodeFlags("Colors", ImGuiTreeNodeFlags_DefaultOpen)) {
            if (igBeginTable("##axes_colors_table", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0.0f, 0.0f}, 0)) {
                igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 1.0f, 0);
                igTableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, 1.0f, 0);

                axes_color_row("+X-Axis Color:", render_ctx->x_axis_pos_color);
                axes_color_row("-X-Axis Color:", render_ctx->x_axis_neg_color);

                axes_color_row("+Y-Axis Color:", render_ctx->y_axis_pos_color);
                axes_color_row("-Y-Axis Color:", render_ctx->y_axis_neg_color);

                axes_color_row("+Z-Axis Color:", render_ctx->z_axis_pos_color);
                axes_color_row("-Z-Axis Color:", render_ctx->z_axis_neg_color);

                igEndTable();
            }
        }

    }

    igEnd();

}
