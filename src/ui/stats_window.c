#pragma once

#include <math.h>
#include "..\app\app_types.h"
#include "..\formating.c"

// Рисовать плавающее ImGui-окно Stats со статистикой
void draw_stats_window(Application * app) {

    if (!show_stats_window) {
        return;
    }

    RenderContext * render_ctx = &app->render_ctx;

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){380.0f, 200.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("Stats", &show_stats_window, ImGuiWindowFlags_None)) {

        if (igBeginTable("StatsParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0.0f, 0.0f}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

            char buffer[15];

            // FPS
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("FPS:");
            igTableSetColumnIndex(1);
            igText("%d", (int)round(app->stats.fps));

            // Children Count
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Children Count:");
            igTableSetColumnIndex(1);
            format_uint32_with_spaces(render_ctx->children_count, buffer);
            igText("%s", buffer);

            // Vertices Count
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Vertices Count:");
            igTableSetColumnIndex(1);
            format_uint32_with_spaces(app->stats.total_vertices, buffer);
            igText("%s", buffer);

            // Triangles Count
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Triangles Count:");
            igTableSetColumnIndex(1);
            format_uint32_with_spaces(app->stats.total_indices / 3, buffer);
            igText("%s", buffer);

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }

    }

    igEnd();

}
