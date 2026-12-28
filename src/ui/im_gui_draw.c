#pragma once

#include "..\overlay\overlay_grid.c"
#include "..\overlay\overlay_types.h"
#include "..\globals.c"
#include "..\formating.c"
#include "..\render.h"
#include "..\app\app_types.h"
#include "..\version.h"
#include "..\types.h"
#include "im_gui_theme.c"

bool show_main_window = true;
bool show_stats_window = false;
bool show_shading_window = false;
bool show_viewport_window = false;
bool show_overlays_window = false;
bool show_grid_window = false;
bool show_navigation_window = false;
bool show_theme_window = false;
bool show_gui_theme_window = false;
bool show_prefs_window = false;
bool show_outliner_window = false;
bool show_uv_viewer_window = false;
bool show_file_browser_window = false;
bool show_axes_window = false;
bool show_about_window = false;
bool show_spreadsheet_window = false;

// Индекс выбранного child-визуала в окне Outliner (-1 — ничего не выбрано)
int selected_child = -1;

float menu_bar_height = 0.0f;

#include "im_gui_draw_main_menu.c"
#include "..\prefs\prefs_utils.c"
#include "uv_viewer.c"
#include "file_browser.c"
#include "axes_window.c"
#include "about_window.c"
#include "preferences_window.c"
#include "viewport_window.c"
#include "navigation_window.c"
#include "stats_window.c"
#include "shading_window.c"
#include "overlays_window.c"
#include "grid_window.c"
#include "theme_window.c"
#include "gui_theme_window.c"
#include "spreadsheet_window.c"

void update_fps(Application* app) {

    // Получаем текущее время
    double current_time = igGetTime();

    // Вычисляем дельту времени между кадрами
    double delta_time = current_time - app->stats.last_time;

    // Устанавливаем предыдущее время
    app->stats.last_time = current_time;

    // Предотвращаем деление на ноль
    if (delta_time > 0.0) {

        // FPS = 1 / время кадра в секундах
        app->stats.fps = 1.0 / delta_time;

    }

}

// Рисовать окно Outliner (список child-визуалов текущего ogf файла)
void draw_outliner(Application* app) {

    if (!show_outliner_window) {
        return;
    }

    // Получить указатель на главный вьюпорт
    ImGuiViewport* viewport = igGetMainViewport();

    // Ширина окна по умолчанию
    const float outliner_width = 250.0f;

    // Начальная позиция окна (справа) — далее пользователь может свободно перемещать окно
    ImVec2 pivot = {0.0f, 0.0f};
    igSetNextWindowPos((ImVec2){viewport->WorkSize.x - outliner_width - 20.0f, menu_bar_height + 20.0f}, ImGuiCond_FirstUseEver, pivot);

    // Начальный размер окна — далее размер можно менять за края
    igSetNextWindowSize((ImVec2){outliner_width, 500.0f}, ImGuiCond_FirstUseEver);

    // Окно можно перемещать, менять его размер и закрывать крестиком
    igBegin("Outliner", &show_outliner_window, ImGuiWindowFlags_None);

    if (app->file_type == FILE_OGF && app->file != NULL) {

        OgfFile* ogf = (OgfFile*)app->file;

        // Сбросить выделение, если child с таким индексом больше нет
        if (selected_child >= (int)ogf->children_count) {
            selected_child = -1;
        }

        // Клиппер, чтобы не рисовать невидимые элементы списка
        ImGuiListClipper* clipper = ImGuiListClipper_ImGuiListClipper();
        ImGuiListClipper_Begin(clipper, (int)ogf->children_count, -1.0f);

        while (ImGuiListClipper_Step(clipper)) {

            for (int i = clipper->DisplayStart; i < clipper->DisplayEnd; i++) {

                // Имя элемента списка
                char label[32];
                snprintf(label, sizeof(label), "visual_%d", i);

                // Выделение одного child по ЛКМ
                if (igSelectable_Bool(label, selected_child == i, ImGuiSelectableFlags_None, (ImVec2){0, 0})) {
                    selected_child = i;
                }

            }

        }

        ImGuiListClipper_End(clipper);
        ImGuiListClipper_destroy(clipper);

    } else {
        igText("No OGF file opened");
    }

    igEnd();

}

void draw_ui(Application* app) {

    ImGui_ImplGlfw_NewFrame();
    ImGui_ImplOpenGL3_NewFrame();
    igNewFrame();

    update_fps(app);

    // Главное меню вверху
    draw_main_menu(app);

    // Рисовать окно Outliner (список child-визуалов справа)
    draw_outliner(app);

    // Рисовать плавающее окно UV Viewer
    draw_uv_viewer(app);

    // Рисовать плавающее окно File Browser
    draw_file_browser(app);

    // Рисовать плавающее окно Axes
    draw_axes_window(app);

    // Рисовать плавающее окно About
    draw_about_window(app);

    // Рисовать плавающее окно Preferences
    draw_preferences_window(app);

    // Рисовать плавающее окно Viewport
    draw_viewport_window(app);

    // Рисовать плавающее окно Navigation
    draw_navigation_window(app);

    // Рисовать плавающее окно Stats
    draw_stats_window(app);

    // Рисовать плавающее окно Shading
    draw_shading_window(app);

    // Рисовать плавающее окно Overlays
    draw_overlays_window(app);

    // Рисовать плавающее окно Grid
    draw_grid_window(app);

    // Рисовать плавающее окно Theme
    draw_theme_window(app);

    // Рисовать плавающее окно GUI Theme
    draw_gui_theme_window();

    // Рисовать плавающее окно Spreadsheet
    draw_spreadsheet_window(app);

    igRender();
    ImGui_ImplOpenGL3_RenderDrawData(igGetDrawData());

}
