#pragma once

#include "..\app\app_types.h"
#include "..\version.h"

// Рисовать плавающее ImGui-окно About с информацией о программе
void draw_about_window(Application * app) {

    (void)app;

    if (!show_about_window) {
        return;
    }

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){360.0f, 140.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("About", &show_about_window, ImGuiWindowFlags_None)) {

        if (igBeginTable("AboutInfoTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0.0f, 0.0f}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 1.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 2.0f, 0);

            // версия
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Version:");
            igTableSetColumnIndex(1);
            igText("%d.%d.%d-%s", VERSION_MAJOR, VERSION_MINOR, VERSION_PATCH, VERSION_SUFFIX);

            // дата
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Date:");
            igTableSetColumnIndex(1);
            igText("%d-%d-%d", YEAR, MONTH, DAY);

            // автор
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Author:");
            igTableSetColumnIndex(1);
            igText("%s", AUTHOR);

            igEndTable();

        }

        // URL
        igTextLinkOpenURL(URL, URL);

    }

    igEnd();

}
