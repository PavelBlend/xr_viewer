#pragma once

#include "..\app\app_types.h"
#include "..\globals.c"

// Рисовать плавающее ImGui-окно Viewport с параметрами вьюпорта
void draw_viewport_window(Application * app) {

    if (!show_viewport_window) {
        return;
    }

    RenderContext * render_ctx = &app->render_ctx;

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){380.0f, 260.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("Viewport", &show_viewport_window, ImGuiWindowFlags_None)) {

        if (igBeginTable("ViewportParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0.0f, 0.0f}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

            // FOV
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("FOV:");
            igTableSetColumnIndex(1);
            igDragFloat("##fov", &fov, 0.5f, 10.0f, 120.0f, "%.1f", 0);

            // Far Plane
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Far Plane:");
            igTableSetColumnIndex(1);
            igDragFloat("##far_plane", &far_plane, 0.5f, 1.0f, 100000.0f, "%.1f", 0);

            // Near Plane
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Near Plane:");
            igTableSetColumnIndex(1);
            igDragFloat("##near_plane", &near_plane, 0.5f, 0.00001f, 1.0f, "%.4f", 0);

            // V-Sync
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("V-Sync:");
            igTableSetColumnIndex(1);
            igCheckbox("##vsync", &render_ctx->vsync);

            // Cull Face
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Cull Face:");
            igTableSetColumnIndex(1);
            igCheckbox("##cull_face", &render_ctx->cull_face);

            // Cull Edge
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Cull Edge:");
            igTableSetColumnIndex(1);
            igCheckbox("##cull_edge", &render_ctx->cull_edge);

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }

    }

    igEnd();

}
