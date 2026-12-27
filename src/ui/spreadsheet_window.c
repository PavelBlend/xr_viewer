#pragma once

#include "..\app\app_types.h"
#include "..\color_utils.c"

// Индекс выбранного типа данных в Spreadsheet (пока только Visuals Color = 0)
static int ss_selected_type = 0;

// Рисовать плавающее ImGui-окно Spreadsheet с табличным редактированием параметров
void draw_spreadsheet_window(Application * app) {

    if (!show_spreadsheet_window) {
        return;
    }

    RenderContext * render_ctx = &app->render_ctx;

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){460.0f, 520.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){260.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("Spreadsheet", &show_spreadsheet_window, ImGuiWindowFlags_None)) {

        // Выпадающий список типа отображаемой информации
        const char * type_names[] = { "Visuals Color" };
        const int types_count = (int)(sizeof(type_names) / sizeof(type_names[0]));

        if (ss_selected_type < 0 || ss_selected_type >= types_count) {
            ss_selected_type = 0;
        }

        if (igBeginCombo("Type", type_names[ss_selected_type], ImGuiComboFlags_None)) {
            for (int i = 0; i < types_count; i++) {
                bool is_selected = (ss_selected_type == i);
                if (igSelectable_Bool(type_names[i], is_selected, ImGuiSelectableFlags_None, (ImVec2){0.0f, 0.0f})) {
                    ss_selected_type = i;
                }
                if (is_selected) {
                    igSetItemDefaultFocus();
                }
            }
            igEndCombo();
        }

        // Таблица Visuals Color: колонка id визуала и колонка его цвета
        if (ss_selected_type == 0) {

            if (app->file_type != FILE_OGF || app->file == NULL) {
                igText("No OGF file opened");
            } else {

                OgfFile * ogf = (OgfFile *)app->file;

                if (ogf->children_count == 0) {
                    igText("Model has no visuals");
                } else {

                    // Гарантировать наличие массива цветов визуалов
                    if (render_ctx->meshes_color == NULL) {
                        gen_gray_meshes_color(app);
                    }

                    ImVec2 avail = igGetContentRegionAvail();
                    igBeginChild_Str("##ss_table_frame", avail, ImGuiChildFlags_Borders, ImGuiWindowFlags_None);

                    if (igBeginTable("SpreadsheetVisualsTable", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchSame, (ImVec2){0.0f, 0.0f}, 0)) {

                        igTableSetupColumn("Visual", ImGuiTableColumnFlags_WidthStretch, 1.0f, 0);
                        igTableSetupColumn("Color",  ImGuiTableColumnFlags_WidthStretch, 1.0f, 0);

                        for (uint32_t child_id = 0; child_id < ogf->children_count; child_id++) {
                            igTableNextRow(0, 0.0f);

                            // 1. Идентификатор визуала (как в Outliner: visual_0, visual_125 и т.д.)
                            igTableSetColumnIndex(0);
                            igText("visual_%u", child_id);

                            // 2. Цвет визуала (изменяется напрямую в массиве meshes_color)
                            igTableSetColumnIndex(1);
                            char color_id[64];
                            snprintf(color_id, sizeof(color_id), "##ss_color_%u", child_id);
                            igColorEdit3(
                                color_id,
                                &render_ctx->meshes_color[child_id * 3],
                                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
                            );
                        }

                        igEndTable();

                    }

                    igEndChild();

                }

            }

        }

    }

    igEnd();

}
