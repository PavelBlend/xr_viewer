#pragma once

#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "GL/glew.h"
#include "SOIL2.h"

#ifndef COBJMACROS
#define COBJMACROS
#endif
#include <shobjidl.h>

#include "..\app\app_types.h"
#include "..\string.c"
#include "..\tex_io.c"

// Установить папку текстур (всегда копия в куче, с завершающим обратным слэшем для get_abs_tex_path)
void set_textures_folder(Application * app, const char * new_folder) {

    if (new_folder == NULL) {
        new_folder = "";
    }

    size_t len = strlen(new_folder);
    bool need_sep = (len > 0 && new_folder[len - 1] != '\\' && new_folder[len - 1] != '/');

    char * folder_copy = malloc(len + (need_sep ? 2 : 1));
    memcpy(folder_copy, new_folder, len);

    if (need_sep) {
        folder_copy[len++] = '\\';
    }

    folder_copy[len] = '\0';

    if (app->prefs.tex_folder != NULL) {
        free(app->prefs.tex_folder);
    }

    app->prefs.tex_folder = folder_copy;

}

// Получить полный путь к файлу настроек xr_viewer.ini (рядом с исполняемым файлом)
static void get_prefs_ini_path(Application * app, char * out_path, size_t out_size) {
    snprintf(out_path, out_size, "%s\\xr_viewer.ini", app->exe_dir);
}

// Прочитать настройки из xr_viewer.ini (секция [settings]) при запуске программы
void load_preferences(Application * app) {

    char ini_path[MAX_PATH * 2];
    get_prefs_ini_path(app, ini_path, sizeof(ini_path));

    char folder_buf[32768];
    DWORD read_len = GetPrivateProfileStringA(
        "settings",
        "textures_folder",
        "",
        folder_buf,
        sizeof(folder_buf),
        ini_path
    );

    if (read_len > 0) {
        set_textures_folder(app, folder_buf);
    }

}

// Сохранить настройки в xr_viewer.ini (секция [settings]) — вызывается только по кнопке Save
bool save_preferences(Application * app) {

    char ini_path[MAX_PATH * 2];
    get_prefs_ini_path(app, ini_path, sizeof(ini_path));

    const char * folder = (app->prefs.tex_folder != NULL) ? app->prefs.tex_folder : "";

    BOOL ok = WritePrivateProfileStringA("settings", "textures_folder", folder, ini_path);

    return ok != 0;

}

// Перезагрузить пути и OpenGL-текстуры модели для новой папки текстур
void reload_textures(Application * app) {

    if (app->file_type != FILE_OGF || app->file == NULL || app->render_ctx.textures == NULL) {
        return;
    }

    OgfFile * ogf = (OgfFile*) app->file;

    for (uint32_t i = 0; i < app->render_ctx.children_count && i < ogf->children_count; i++) {

        if (ogf->children[i].texture == NULL) {
            app->render_ctx.textures[i] = 0;
            continue;
        }

        // Пересчитать абсолютный путь к текстуре по новой папке
        if (ogf->children[i].texture_path != NULL) {
            free(ogf->children[i].texture_path);
        }
        ogf->children[i].texture_path = get_abs_tex_path(app, ogf->children[i].texture);

        // Загрузить текстуру (кэш учитывает полный путь, поэтому новая папка загрузится заново)
        app->render_ctx.textures[i] = load_dds_texture(ogf->children[i].texture_path);

    }

}

// Открыть стандартный диалог Windows выбора папки с переключением дисков (C:, D:, E: и т.д.)
// Возвращает true, если пользователь выбрал папку и подтвердил выбор
bool browse_textures_folder(Application * app) {

    bool selected = false;

    HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    bool uninitialize_com = SUCCEEDED(hr);

    IFileOpenDialog * dialog = NULL;
    hr = CoCreateInstance(&CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, &IID_IFileOpenDialog, (void**)&dialog);

    if (SUCCEEDED(hr) && dialog != NULL) {

        DWORD options = 0;
        IFileOpenDialog_GetOptions(dialog, &options);
        IFileOpenDialog_SetOptions(dialog, options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_DONTADDTORECENT);
        IFileOpenDialog_SetTitle(dialog, L"Select Textures Folder");

        // Открыть диалог сразу в текущей папке текстур (если она задана)
        if (app->prefs.tex_folder != NULL && app->prefs.tex_folder[0] != '\0') {

            int wlen = MultiByteToWideChar(CP_ACP, 0, app->prefs.tex_folder, -1, NULL, 0);
            if (wlen > 0) {
                LPWSTR wide_current = (LPWSTR)malloc(sizeof(wchar_t) * (size_t)wlen);
                if (wide_current != NULL) {
                    MultiByteToWideChar(CP_ACP, 0, app->prefs.tex_folder, -1, wide_current, wlen);
                    IShellItem * start_folder = NULL;
                    if (SUCCEEDED(SHCreateItemFromParsingName(wide_current, NULL, &IID_IShellItem, (void**)&start_folder)) && start_folder != NULL) {
                        IFileOpenDialog_SetFolder(dialog, start_folder);
                        IShellItem_Release(start_folder);
                    }
                    free(wide_current);
                }
            }

        }

        // Показать модальный диалог поверх главного окна
        if (SUCCEEDED(IFileOpenDialog_Show(dialog, app->window.hwnd))) {

            IShellItem * result_item = NULL;
            if (SUCCEEDED(IFileOpenDialog_GetResult(dialog, &result_item)) && result_item != NULL) {

                LPWSTR wide_path = NULL;
                if (SUCCEEDED(IShellItem_GetDisplayName(result_item, SIGDN_FILESYSPATH, &wide_path)) && wide_path != NULL) {

                    // Перевести путь из UTF-16 в ANSI (совместимо с fopen/SOIL2)
                    int size = WideCharToMultiByte(CP_ACP, 0, wide_path, -1, NULL, 0, NULL, NULL);
                    if (size > 0) {
                        char * ansi_path = (char*)malloc((size_t)size);
                        if (ansi_path != NULL) {
                            WideCharToMultiByte(CP_ACP, 0, wide_path, -1, ansi_path, size, NULL, NULL);
                            set_textures_folder(app, ansi_path);
                            selected = true;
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

    return selected;

}
