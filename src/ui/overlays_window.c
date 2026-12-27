#pragma once

#include "..\app\app_types.h"
#include "..\overlay\overlay_grid.c"

// Рисовать плавающее ImGui-окно Overlays с настройками наложений
void draw_overlays_window(Application * app) {

    if (!show_overlays_window) {
        return;
    }

    OverlayContext * overlay_ctx = &app->overlay_ctx;

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){380.0f, 600.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("Overlays", &show_overlays_window, ImGuiWindowFlags_None)) {

        if (igBeginTable("OverlaysParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0.0f, 0.0f}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

            // Draw Faces
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Draw Faces:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_faces", &overlay_ctx->draw_faces);

            // Draw Edges
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Draw Edges:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_edges", &overlay_ctx->draw_edges);

            // Draw Points
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Draw Points:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_points", &overlay_ctx->draw_points);

            // Normals
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Normals:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_normals", &overlay_ctx->draw_normals);

            // Normal Length
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Normal Length:");
            igTableSetColumnIndex(1);
            if (igDragFloat("##normal_length", &overlay_ctx->normal_length, 0.01f, 0.0f, 100.0f, "%.3f", 0)) {
                generate_normals(app);
            }

            // Normal Width
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Normal Width:");
            igTableSetColumnIndex(1);
            igDragFloat("##normal_width", &overlay_ctx->normal_width, 0.1f, 1.0f, 10.0f, "%.1f", 0);

            // Tangents
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Tangents:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_tangents", &overlay_ctx->draw_tangents);

            // Tangent Length
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Tangent Length:");
            igTableSetColumnIndex(1);
            if (igDragFloat("##tangent_length", &overlay_ctx->tangent_length, 0.01f, 0.0f, 100.0f, "%.3f", 0)) {
                generate_tangents(app);
            }

            // Tangent Width
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Tangent Width:");
            igTableSetColumnIndex(1);
            igDragFloat("##tangent_width", &overlay_ctx->tangent_width, 0.1f, 1.0f, 10.0f, "%.1f", 0);

            // Bitangents
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Bitangents:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_bitangents", &overlay_ctx->draw_bitangents);

            // Bitangent Length
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Bitangent Length:");
            igTableSetColumnIndex(1);
            if (igDragFloat("##bitangent_length", &overlay_ctx->bitangent_length, 0.01f, 0.0f, 100.0f, "%.3f", 0)) {
                generate_bitangents(app);
            }

            // Bitangent Width
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Bitangent Width:");
            igTableSetColumnIndex(1);
            igDragFloat("##bitangent_width", &overlay_ctx->bitangent_width, 0.1f, 1.0f, 10.0f, "%.1f", 0);

            // Draw B-Box
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Draw B-Box:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_bbox", &overlay_ctx->draw_bbox);

            // Navigation Center
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Navigation Center:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_navigation_center", &overlay_ctx->draw_navigation_center);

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

            // Point Size
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Point Size:");
            igTableSetColumnIndex(1);
            igDragFloat("##point_size", &overlay_ctx->point_size, 1.0f, 1.0f, 10.0f, "%.2f", 0);

            // Edge Width
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Edge Width:");
            igTableSetColumnIndex(1);
            igDragFloat("##edge_width", &overlay_ctx->edge_width, 1.0f, 1.0f, 5.0f, "%.2f", 0);

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }

    }

    igEnd();

}
