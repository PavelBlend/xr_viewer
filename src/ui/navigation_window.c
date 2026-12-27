#pragma once

#include <float.h>
#include "..\app\app_types.h"
#include "..\globals.c"

// Рисовать плавающее ImGui-окно Navigation с параметрами навигации камеры
void draw_navigation_window(Application * app) {

    (void)app;

    if (!show_navigation_window) {
        return;
    }

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){380.0f, 280.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("Navigation", &show_navigation_window, ImGuiWindowFlags_None)) {

        if (igBeginTable("NavigationParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0.0f, 0.0f}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

            // Pan X
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Pan X:");
            igTableSetColumnIndex(1);
            igDragFloat("##pan_x", &pan_x, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Pan Y
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Pan Y:");
            igTableSetColumnIndex(1);
            igDragFloat("##pan_y", &pan_y, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Pan Z
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Pan Z:");
            igTableSetColumnIndex(1);
            igDragFloat("##pan_z", &pan_z, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Angle X
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Angle X:");
            igTableSetColumnIndex(1);
            igDragFloat("##camera_angle_x", &camera_angle_x, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Angle Y
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Angle Y:");
            igTableSetColumnIndex(1);
            igDragFloat("##camera_angle_y", &camera_angle_y, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Zoom
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Zoom:");
            igTableSetColumnIndex(1);
            igDragFloat("##zoom", &zoom, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }

    }

    igEnd();

}
