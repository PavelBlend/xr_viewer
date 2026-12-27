#pragma once

#include "..\app\app_types.h"
#include "..\prefs\prefs_utils.c"

// Рисовать плавающее ImGui-окно Preferences с настройками программы
void draw_preferences_window(Application * app) {

    if (!show_prefs_window) {
        return;
    }

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){560.0f, 200.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("Preferences", &show_prefs_window, ImGuiWindowFlags_None)) {

        if (igBeginTable("PrefsParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0.0f, 0.0f}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 380.0f, 0);

            // Textures Folder
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Textures Folder:");
            igTableSetColumnIndex(1);
            if (app->prefs.tex_folder != NULL && app->prefs.tex_folder[0] != '\0') {
                igTextWrapped("\"%s\"", app->prefs.tex_folder);
            } else {
                igText("(not selected)");
            }
            if (igButton("Browse...##tex_folder_browse", (ImVec2){-1.0f, 0.0f})) {
                if (browse_textures_folder(app)) {
                    reload_textures(app);
                }
            }

            // Кнопка сохранения настроек в xr_viewer.ini
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Save Settings:");
            igTableSetColumnIndex(1);
            if (igButton("Save##prefs_save", (ImVec2){-1.0f, 0.0f})) {
                save_preferences(app);
            }

            // Textures Extension
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Textures Extension:");
            igTableSetColumnIndex(1);
            igText("\"%s\"", app->prefs.tex_ext);

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }

    }

    igEnd();

}
