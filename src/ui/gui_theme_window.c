#pragma once

#include "im_gui_theme.c"

// Нарисовать строку таблицы с выбором цвета ImGui
static void draw_gui_theme_color_row(const char* label, const char* id, ImVec4* color) {

    igTableNextRow(0, 0.0f);
    igTableSetColumnIndex(0);
    igText("%s", label);
    igTableSetColumnIndex(1);
    float col[3] = { color->x, color->y, color->z };
    if (igColorEdit3(
        id,
        col,
        ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
    )) {
        color->x = col[0];
        color->y = col[1];
        color->z = col[2];
    }

}

// Рисовать плавающее ImGui-окно GUI Theme с цветами интерфейса ImGui
void draw_gui_theme_window(void) {

    if (!show_gui_theme_window) {
        return;
    }

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igSetNextWindowSize((ImVec2){380.0f, 520.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){400.0f, 80.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("GUI Theme", &show_gui_theme_window, ImGuiWindowFlags_None)) {

        ImVec4* colors = igGetStyle()->Colors;

        if (igBeginTable("GuiThemeTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0, 0}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

            draw_gui_theme_color_row("Text:",                      "##gui_theme_text",                    &colors[ImGuiCol_Text]);
            draw_gui_theme_color_row("Text Link:",                 "##gui_theme_text_link",               &colors[ImGuiCol_TextLink]);
            draw_gui_theme_color_row("Window Bg:",                 "##gui_theme_window_bg",               &colors[ImGuiCol_WindowBg]);
            draw_gui_theme_color_row("Title Bg:",                  "##gui_theme_title_bg",                &colors[ImGuiCol_TitleBg]);
            draw_gui_theme_color_row("Title Bg Active:",           "##gui_theme_title_bg_active",         &colors[ImGuiCol_TitleBgActive]);
            draw_gui_theme_color_row("Menu Bar Bg:",               "##gui_theme_menu_bar_bg",             &colors[ImGuiCol_MenuBarBg]);
            draw_gui_theme_color_row("Popup Bg:",                  "##gui_theme_popup_bg",                &colors[ImGuiCol_PopupBg]);
            draw_gui_theme_color_row("Frame Bg:",                  "##gui_theme_frame_bg",                &colors[ImGuiCol_FrameBg]);
            draw_gui_theme_color_row("Frame Bg Hovered:",          "##gui_theme_frame_bg_hovered",        &colors[ImGuiCol_FrameBgHovered]);
            draw_gui_theme_color_row("Frame Bg Active:",           "##gui_theme_frame_bg_active",         &colors[ImGuiCol_FrameBgActive]);
            draw_gui_theme_color_row("Header:",                    "##gui_theme_header",                  &colors[ImGuiCol_Header]);
            draw_gui_theme_color_row("Header Hovered:",            "##gui_theme_header_hovered",          &colors[ImGuiCol_HeaderHovered]);
            draw_gui_theme_color_row("Header Active:",             "##gui_theme_header_active",           &colors[ImGuiCol_HeaderActive]);
            draw_gui_theme_color_row("Scrollbar Bg:",              "##gui_theme_scrollbar_bg",            &colors[ImGuiCol_ScrollbarBg]);
            draw_gui_theme_color_row("Scrollbar Grab:",            "##gui_theme_scrollbar_grab",          &colors[ImGuiCol_ScrollbarGrab]);
            draw_gui_theme_color_row("Scrollbar Grab Hovered:",    "##gui_theme_scrollbar_grab_hovered",  &colors[ImGuiCol_ScrollbarGrabHovered]);
            draw_gui_theme_color_row("Scrollbar Grab Active:",     "##gui_theme_scrollbar_grab_active",   &colors[ImGuiCol_ScrollbarGrabActive]);

            // Кнопка сброса цветов к стандартной теме
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Reset Theme:");
            igTableSetColumnIndex(1);
            if (igButton("Reset##gui_theme_reset", (ImVec2){0, 0})) {
                cimgui_set_theme();
            }

            igEndTable();

        }

    }

    igEnd();

}
