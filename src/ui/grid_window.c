#pragma once

#include "..\app\app_types.h"
#include "..\overlay\overlay_grid.c"

// Рисовать плавающее ImGui-окно Grid с настройками координатной сетки
void draw_grid_window(Application * app) {

    if (!show_grid_window) {
        return;
    }

    OverlayContext * overlay_ctx = &app->overlay_ctx;

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){380.0f, 140.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("Grid", &show_grid_window, ImGuiWindowFlags_None)) {

        if (igBeginTable("GridParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0.0f, 0.0f}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

            // Draw Grid
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Draw Grid:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_grid", &overlay_ctx->draw_grid);

            // Grid Steps
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Grid Steps:");
            igTableSetColumnIndex(1);
            if (igDragInt("##grid_steps", &overlay_ctx->grid_steps, 1.0f, 1, 1000, "%d", 0)) {
                generate_grid(app);
            }

            // Grid Size
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Grid Size:");
            igTableSetColumnIndex(1);
            if (igDragFloat("##grid_size", &overlay_ctx->grid_size, 1.0f, 0.1f, 100.0f, "%.2f", 0)) {
                generate_grid(app);
            }

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }

    }

    igEnd();

}
