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
bool show_stats_window = true;
bool show_shading_window = true;
bool show_viewport_window = true;
bool show_overlays_window = true;
bool show_navigation_window = true;
bool show_theme_window = true;
bool show_gui_theme_window = true;
bool show_prefs_window = true;
bool show_outliner_window = false;
bool show_uv_viewer_window = false;
bool show_file_browser_window = true;

// Индекс выбранного child-визуала в окне Outliner (-1 — ничего не выбрано)
int selected_child = -1;

float menu_bar_height = 0.0f;

#include "im_gui_draw_main_menu.c"
#include "..\prefs\prefs_utils.c"
#include "uv_viewer.c"
#include "file_browser.c"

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

    // Ширина окна
    const float outliner_width = 250.0f;

    // Установить позицию окна (справа)
    ImVec2 pivot = {0.0f, 0.0f};
    igSetNextWindowPos((ImVec2){viewport->WorkSize.x - outliner_width, menu_bar_height}, ImGuiCond_Always, pivot);

    // Установить размер окна
    igSetNextWindowSize((ImVec2){outliner_width, viewport->WorkSize.y}, ImGuiCond_Always);

    // Окно закрывается крестиком в заголовке
    igBegin("Outliner", &show_outliner_window, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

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

// Рисовать панель с цветами интерфейса ImGui
void draw_gui_theme_panel(void) {

    if (igCollapsingHeader_BoolPtr("GUI Theme", &show_gui_theme_window, ImGuiTreeNodeFlags_DefaultOpen)) {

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

}

void draw_ui(Application* app) {

    ImGui_ImplGlfw_NewFrame();
    ImGui_ImplOpenGL3_NewFrame();
    igNewFrame();

    RenderContext *  render_ctx  = &app->render_ctx  ;
    OverlayContext * overlay_ctx = &app->overlay_ctx ;

    update_fps(app);

    // Главное меню вверху
    draw_main_menu(app);

    // Получаем указатель на главный вьюпорт
    ImGuiViewport* viewport = igGetMainViewport();

    // Установить позицию окна
    ImVec2 pivot = {0.0f, 0.0f};
    igSetNextWindowPos ((ImVec2){0.0f,   menu_bar_height},      ImGuiCond_Always, pivot);

    // Установить размер окна
    igSetNextWindowSize((ImVec2){350.0f, viewport->WorkSize.y}, ImGuiCond_Always);

    igBegin("Side Bar", NULL, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar);

    if (igBeginTable("ParamsTable1", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0, 0}, 0)) {

        igTableSetupColumn("Parameter1", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
        igTableSetupColumn("Value1",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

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

    igDummy((ImVec2){0, 10});

    // общая строка символов для меток в интерфейсе
    char buffer[15];

    // Рисовать окно со статистикой
    if (igCollapsingHeader_BoolPtr("Stats", &show_stats_window, ImGuiTreeNodeFlags_DefaultOpen)) {

        if (igBeginTable("ParamsTable2", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0,0}, 0)) {

            igTableSetupColumn("Parameter2", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value2",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

            // FPS
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("FPS:");
            igTableSetColumnIndex(1);
            igText("%d", (int)round(app->stats.fps));

            // Children Count
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Children Count:");
            igTableSetColumnIndex(1);
            format_uint32_with_spaces(render_ctx->children_count, buffer);
            igText("%s", buffer);

            // Vertices Count
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Vertices Count:");
            igTableSetColumnIndex(1);
            format_uint32_with_spaces(app->stats.total_vertices, buffer);
            igText("%s", buffer);

            // Triangles Count
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Triangles Count:");
            igTableSetColumnIndex(1);
            format_uint32_with_spaces(app->stats.total_indices / 3, buffer);
            igText("%s", buffer);

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }

    }

    // Рисовать окно с параметрами вьюпорта
    if (igCollapsingHeader_BoolPtr("Viewport", &show_viewport_window, ImGuiTreeNodeFlags_DefaultOpen)) {

        if (igBeginTable("ParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0,0}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

            // FOV
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("FOV:");
            igTableSetColumnIndex(1);
            igDragFloat("##fov", &fov, 0.5f, 10.0f, 120.0f, "%.1f", 0);

            // Far Plane
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Far Plane:");
            igTableSetColumnIndex(1);
            igDragFloat("##far_plane", &far_plane, 0.5f, 1.0f, 100000.0f, "%.1f", 0);

            // Near Plane
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Near Plane:");
            igTableSetColumnIndex(1);
            igDragFloat("##near_plane", &near_plane, 0.5f, 0.00001f, 1.0f, "%.4f", 0);

            // V-Sync
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("V-Sync:");
            igTableSetColumnIndex(1);
            igCheckbox("##vsync", &render_ctx->vsync);

            // Cull Face
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Cull Face:");
            igTableSetColumnIndex(1);
            igCheckbox("##cull_face", &render_ctx->cull_face);

            // Cull Edge
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Cull Edge:");
            igTableSetColumnIndex(1);
            igCheckbox("##cull_edge", &render_ctx->cull_edge);

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }
    }

    // Рисовать окно с параметрами для шейдинга
    if (igCollapsingHeader_BoolPtr("Shading", &show_shading_window, ImGuiTreeNodeFlags_DefaultOpen)) {

        if (igBeginTable("ParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0,0}, 0)) {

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

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }
    }

    // Рисовать окно с настройками наложений
    if (igCollapsingHeader_BoolPtr("Overlays", &show_overlays_window, ImGuiTreeNodeFlags_DefaultOpen)) {

        if (igBeginTable("ParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0,0}, 0)) {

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

            // Draw +X-Axis
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Draw +X-Axis:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_pos_x_axis", &overlay_ctx->draw_axis_x_pos);

            // Draw -X-Axis
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Draw -X-Axis:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_neg_x_axis", &overlay_ctx->draw_axis_x_neg);

            // Draw +Y-Axis
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Draw +Y-Axis:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_pos_y_axis", &overlay_ctx->draw_axis_y_pos);

            // Draw -Y-Axis
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Draw -Y-Axis:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_neg_y_axis", &overlay_ctx->draw_axis_y_neg);

            // Draw +Z-Axis
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Draw +Z-Axis:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_pos_z_axis", &overlay_ctx->draw_axis_z_pos);

            // Draw -Z-Axis
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Draw -Z-Axis:");
            igTableSetColumnIndex(1);
            igCheckbox("##draw_neg_z_axis", &overlay_ctx->draw_axis_z_neg);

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

    // Рисовать окно с цветами темы
    if (igCollapsingHeader_BoolPtr("Theme", &show_theme_window, ImGuiTreeNodeFlags_DefaultOpen)) {

        if (igBeginTable("ParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0,0}, 0)) {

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

            // +X-Axis Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("+X-Axis Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "+X-Axis Color",
                render_ctx->x_axis_pos_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // -X-Axis Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("-X-Axis Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "-X-Axis Color",
                render_ctx->x_axis_neg_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // +Y-Axis Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("+Y-Axis Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "+Y-Axis Color",
                render_ctx->y_axis_pos_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // -Y-Axis Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("-Y-Axis Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "-Y-Axis Color",
                render_ctx->y_axis_neg_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // +Z-Axis Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("+Z-Axis Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "+Z-Axis Color",
                render_ctx->z_axis_pos_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // -Z-Axis Color
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("-Z-Axis Color:");
            igTableSetColumnIndex(1);
            igColorEdit3(
                "-Z-Axis Color",
                render_ctx->z_axis_neg_color,
                ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel
            );

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }
    }

    // Рисовать панель с цветами интерфейса ImGui
    draw_gui_theme_panel();

    // Рисовать окно навигации
    if (igCollapsingHeader_BoolPtr("Navigation", &show_navigation_window, ImGuiTreeNodeFlags_DefaultOpen)) {

        if (igBeginTable("ParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0,0}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

            // Pan X
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Pan X:");
            igTableSetColumnIndex(1);
            igDragFloat("##pan_x", &pan_x, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Pan Y
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Pan Y:");
            igTableSetColumnIndex(1);
            igDragFloat("##pan_y", &pan_y, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Pan Z
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Pan Z:");
            igTableSetColumnIndex(1);
            igDragFloat("##pan_z", &pan_z, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Angle X
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Angle X:");
            igTableSetColumnIndex(1);
            igDragFloat("##camera_angle_x", &camera_angle_x, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Angle Y
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Angle Y:");
            igTableSetColumnIndex(1);
            igDragFloat("##camera_angle_y", &camera_angle_y, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Zoom
            igTableNextRow(0, 0.0f);
            igTableSetColumnIndex(0);
            igText("Zoom:");
            igTableSetColumnIndex(1);
            igDragFloat("##zoom", &zoom, 0.01f, -FLT_MAX, FLT_MAX, "%.4f", 0);

            // Закончить рисовать таблицу с параметрами
            igEndTable();

        }
    }

    // Рисовать окно с настройками
    if (igCollapsingHeader_BoolPtr("Preferences", &show_prefs_window, ImGuiTreeNodeFlags_DefaultOpen)) {

        if (igBeginTable("ParamsTable", 2, ImGuiTableFlags_SizingStretchSame, (ImVec2){0,0}, 0)) {

            igTableSetupColumn("Parameter", ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);
            igTableSetupColumn("Value",     ImGuiTableColumnFlags_WidthStretch, 180.0f, 0);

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

    // Рисовать окно Outliner (список child-визуалов справа)
    draw_outliner(app);

    // Рисовать плавающее окно UV Viewer
    draw_uv_viewer(app);

    // Рисовать плавающее окно File Browser
    draw_file_browser(app);

    igRender();
    ImGui_ImplOpenGL3_RenderDrawData(igGetDrawData());

}
