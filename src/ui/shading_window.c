#pragma once

#include "..\app\app_types.h"

// Рисовать плавающее ImGui-окно Shading с параметрами шейдинга
void draw_shading_window(Application * app) {

    if (!show_shading_window) {
        return;
    }

    RenderContext * render_ctx = &app->render_ctx;

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){380.0f, 200.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("Shading", &show_shading_window, ImGuiWindowFlags_None)) {

        if (igBeginTable("ShadingParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0.0f, 0.0f}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

            // Textures
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Textures:");
            igTableSetColumnIndex(1);
            igCheckbox("##textures", &render_ctx->use_textures);

            // Shadeless
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Shadeless:");
            igTableSetColumnIndex(1);
            igCheckbox("##shadeless", &render_ctx->shadeless);

            // Smooth Shading
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Smooth Shading:");
            igTableSetColumnIndex(1);
            igCheckbox("##smooth_shading", &render_ctx->smooth_shading);

            // Ambient
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Ambient:");
            igTableSetColumnIndex(1);
            igDragFloat("##ambient", &render_ctx->ambient, 0.01f, 0.0f, 1.0f, "%.4f", 0);

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }

    }

    igEnd();

}
