#pragma once

#include "..\opengl\opengl_clear.c"
#include "..\app\app.c"
#include "..\app\app_types.h"
#include "..\app\close_file.c"
#include "..\app\open_file.c"

void draw_main_menu(Application* app) {

    if (igBeginMainMenuBar()) {

        ImVec2 menu_size = igGetWindowSize();
        menu_bar_height = menu_size.y;

        // Меню File
        if (igBeginMenu("File", true)) {

            if (igMenuItemEx("Open", "", "", false, true)) {
                if (browse_open_ogf_file(app)) {
                    selected_child = -1;
                }
            }

            if (igMenuItemEx("Close", "", "", false, true)) {
                close_current_file(app);
                selected_child = -1;
            }

            if (igMenuItemEx("Quit", "", "", false, true)) {
                app->running = false;
            }

            igEndMenu();

        }

        // Меню Window
        if (igBeginMenu("Window", true)) {

            if (igMenuItem_Bool("Stats", "", show_stats_window, true)) {
                show_stats_window = !show_stats_window;
            }

            if (igMenuItem_Bool("Viewport", "", show_viewport_window, true)) {
                show_viewport_window = !show_viewport_window;
            }

            if (igMenuItem_Bool("Shading", "", show_shading_window, true)) {
                show_shading_window = !show_shading_window;
            }

            if (igMenuItem_Bool("Overlays", "", show_overlays_window, true)) {
                show_overlays_window = !show_overlays_window;
            }

            if (igMenuItem_Bool("Grid", "", show_grid_window, true)) {
                show_grid_window = !show_grid_window;
            }

            if (igMenuItem_Bool("Theme", "", show_theme_window, true)) {
                show_theme_window = !show_theme_window;
            }

            if (igMenuItem_Bool("GUI Theme", "", show_gui_theme_window, true)) {
                show_gui_theme_window = !show_gui_theme_window;
            }

            if (igMenuItem_Bool("Navigation", "", show_navigation_window, true)) {
                show_navigation_window = !show_navigation_window;
            }

            if (igMenuItem_Bool("Preferences", "", show_prefs_window, true)) {
                show_prefs_window = !show_prefs_window;
            }

            if (igMenuItem_Bool("Outliner", "", show_outliner_window, true)) {
                show_outliner_window = !show_outliner_window;
            }

            if (igMenuItem_Bool("UV Viewer", "", show_uv_viewer_window, true)) {
                show_uv_viewer_window = !show_uv_viewer_window;
            }

            if (igMenuItem_Bool("File Browser", "", show_file_browser_window, true)) {
                show_file_browser_window = !show_file_browser_window;
            }

            if (igMenuItem_Bool("Axes", "", show_axes_window, true)) {
                show_axes_window = !show_axes_window;
            }

            if (igMenuItem_Bool("About", "", show_about_window, true)) {
                show_about_window = !show_about_window;
            }

            if (igMenuItem_Bool("Spreadsheet", "", show_spreadsheet_window, true)) {
                show_spreadsheet_window = !show_spreadsheet_window;
            }

            igEndMenu();

        }

        igEndMainMenuBar();

    }

}
