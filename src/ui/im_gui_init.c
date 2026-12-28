#pragma once

#include <windows.h>
#include "im_gui_utils.c"
#include "im_gui_theme.c"

// Статические диапазоны Unicode для шрифта интерфейса (латиница + общая пунктуация + кириллица).
// Массив должен существовать всё время жизни атласа шрифтов ImGui.
static const ImWchar ui_font_glyph_ranges[] = {
    0x0020, 0x00FF, // Basic Latin + Latin Supplement
    0x2000, 0x206F, // General Punctuation (тире, кавычки и т.д.)
    0x0400, 0x052F, // Cyrillic + Cyrillic Supplement (русский алфавит, включая Ё/ё)
    0
};

// Загрузить системный шрифт Windows с поддержкой кириллицы вместо встроенного ProggyClean (без кириллицы)
static void load_ui_font_with_cyrillic(void) {
    ImGuiIO* io = igGetIO_Nil();

    char win_dir[MAX_PATH];
    if (GetWindowsDirectoryA(win_dir, sizeof(win_dir)) == 0) {
        return;
    }

    const char* font_files[] = { "segoeui.ttf", "arial.ttf", "tahoma.ttf" };
    const int fonts_count = (int)(sizeof(font_files) / sizeof(font_files[0]));

    for (int i = 0; i < fonts_count; i++) {
        char font_path[MAX_PATH + 32];
        snprintf(font_path, sizeof(font_path), "%s\\Fonts\\%s", win_dir, font_files[i]);

        if (GetFileAttributesA(font_path) == INVALID_FILE_ATTRIBUTES) {
            continue;
        }

        ImFont* font = ImFontAtlas_AddFontFromFileTTF(io->Fonts, font_path, 14.0f, NULL, ui_font_glyph_ranges);
        if (font != NULL) {
            io->FontDefault = font;
            return;
        }
    }
}

// Инициализация CImGUI
void c_im_gui_init(Application * app) {

    igCreateContext(NULL);
    ImGui_ImplGlfw_InitForOpenGL(app->window.window_glfw, true);
    ImGui_ImplOpenGL3_Init("#version 460 core");

    // Загрузить шрифт с кириллицей до первого кадра (чтобы корректно отображались русские имена файлов)
    load_ui_font_with_cyrillic();

    // Установить путь к ini файлу настроек
    c_im_gui_set_ini_path(app->exe_dir);

    // Установить тему для CImGUI
    cimgui_set_theme();

}
