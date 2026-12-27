#pragma once

#include <time.h>

#ifndef COBJMACROS
#define COBJMACROS
#endif
#include <shobjidl.h>

#include "app_types.h"
#include "..\types.h"
#include "..\render.h"
#include "..\file_formats.h"
#include "..\string.c"
#include "..\tex_io.c"
#include "..\color_utils.c"
#include "..\overlay\overlay_grid.c"
#include "..\render\rend_init.c"
#include "close_file.c"

// Открыть OGF-файл по пути: закрыть прежний файл (если открыт) и создать ресурсы новой модели.
// Параметры навигации (pan_x, pan_y, pan_z, zoom, camera_angle_x, camera_angle_y) и настройки не меняются.
void open_ogf_file_path(Application * app, const char * file_path) {

    if (file_path == NULL || file_path[0] == '\0') {
        return;
    }

    // Если сцена не пуста — закрыть текущий файл и освободить его память
    if (app->file != NULL || app->file_data != NULL) {
        close_current_file(app);
    }

    // Прочитать новый OGF-файл в память
    read_ogf_file_path(app, (char*)file_path);

    // Создать буферы рендера и наложений модели (использует текущие настройки текстур из app->prefs)
    // Не вызываем init_app / load_shaders / set_camera_position — камера и параметры вида сохраняются
    init_render_resources(app);

    // Обновить заголовок окна с именем нового файла
    if (app->window.window_title != NULL && strcmp(app->window.window_title, "X-Ray Viewer") != 0) {
        free(app->window.window_title);
    }
    create_window_title_string(app);
    if (app->window.window_glfw != NULL) {
        glfwSetWindowTitle(app->window.window_glfw, app->window.window_title);
    }

}

// Показать стандартный браузер файлов Windows с фильтром *.ogf и открыть выбранный файл
// Возвращает true, если пользователь выбрал файл и открыл его
bool browse_open_ogf_file(Application * app) {

    bool opened = false;

    HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    bool uninitialize_com = SUCCEEDED(hr);

    IFileOpenDialog * dialog = NULL;
    hr = CoCreateInstance(&CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, &IID_IFileOpenDialog, (void**)&dialog);

    if (SUCCEEDED(hr) && dialog != NULL) {

        DWORD options = 0;
        IFileOpenDialog_GetOptions(dialog, &options);
        IFileOpenDialog_SetOptions(dialog, options | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST | FOS_PATHMUSTEXIST | FOS_DONTADDTORECENT);
        IFileOpenDialog_SetTitle(dialog, L"Open OGF Model");

        // Фильтр: отображаются только *.ogf файлы
        COMDLG_FILTERSPEC filters[1];
        filters[0].pszName = L"OGF models (*.ogf)";
        filters[0].pszSpec = L"*.ogf";
        IFileOpenDialog_SetFileTypes(dialog, 1, filters);

        // Если текущий файл открыт — открыть браузер в его папке
        if (app->file_path != NULL) {

            char current_dir[MAX_PATH * 2];
            strncpy(current_dir, app->file_path, sizeof(current_dir) - 1);
            current_dir[sizeof(current_dir) - 1] = '\0';

            char * last_sep = strrchr(current_dir, '\\');
            if (last_sep != NULL && last_sep != current_dir) {
                *last_sep = '\0';

                int wlen = MultiByteToWideChar(CP_ACP, 0, current_dir, -1, NULL, 0);
                if (wlen > 0) {
                    LPWSTR wide_dir = (LPWSTR)malloc(sizeof(wchar_t) * (size_t)wlen);
                    if (wide_dir != NULL) {
                        MultiByteToWideChar(CP_ACP, 0, current_dir, -1, wide_dir, wlen);
                        IShellItem * start_folder = NULL;
                        if (SUCCEEDED(SHCreateItemFromParsingName(wide_dir, NULL, &IID_IShellItem, (void**)&start_folder)) && start_folder != NULL) {
                            IFileOpenDialog_SetFolder(dialog, start_folder);
                            IShellItem_Release(start_folder);
                        }
                        free(wide_dir);
                    }
                }
            }

        }

        if (SUCCEEDED(IFileOpenDialog_Show(dialog, app->window.hwnd))) {

            IShellItem * result_item = NULL;
            if (SUCCEEDED(IFileOpenDialog_GetResult(dialog, &result_item)) && result_item != NULL) {

                LPWSTR wide_path = NULL;
                if (SUCCEEDED(IShellItem_GetDisplayName(result_item, SIGDN_FILESYSPATH, &wide_path)) && wide_path != NULL) {

                    int size = WideCharToMultiByte(CP_ACP, 0, wide_path, -1, NULL, 0, NULL, NULL);
                    if (size > 0) {
                        char * ansi_path = (char*)malloc((size_t)size);
                        if (ansi_path != NULL) {
                            WideCharToMultiByte(CP_ACP, 0, wide_path, -1, ansi_path, size, NULL, NULL);
                            open_ogf_file_path(app, ansi_path);
                            opened = true;
                            free(ansi_path);
                        }
                    }

                    CoTaskMemFree(wide_path);

                }

                IShellItem_Release(result_item);

            }

        }

        IFileOpenDialog_Release(dialog);

    }

    if (uninitialize_com) {
        CoUninitialize();
    }

    return opened;

}
