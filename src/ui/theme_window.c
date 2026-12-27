#pragma once

#include "..\app\app_types.h"
#include "..\color_utils.c"

// Рисовать плавающее ImGui-окно Theme с цветами сцены
void draw_theme_window(Application * app) {

    if (!show_theme_window) {
        return;
    }

    RenderContext * render_ctx = &app->render_ctx;

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){380.0f, 340.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("Theme", &show_theme_window, ImGuiWindowFlags_None)) {

        if (igBeginTable("ThemeParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0.0f, 0.0f}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

            // Clear Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Clear Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "Clear Color",
                render_ctx->clear_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // Meshes Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Meshes Color:");
            igTableSetColumnIndex(1);
            if (igColorEdit3(
                "Meshes Color",
                render_ctx->meshes_color_def,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            )) {
                gen_gray_meshes_color(app);
            }

            // Edges Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Edges Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "Edges Color",
                render_ctx->edges_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // Points Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Points Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "Points Color",
                render_ctx->points_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // Normals Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Normals Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "Normals Color",
                render_ctx->normals_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // Tangents Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Tangents Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "Tangents Color",
                render_ctx->tangents_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // Bitangents Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Bitangents Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "Bitangents Color",
                render_ctx->bitangents_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // Grid Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Grid Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "Grid Color",
                render_ctx->grid_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }

    }

    igEnd();

}
