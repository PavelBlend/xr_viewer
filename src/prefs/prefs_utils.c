#pragma once

#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include "GL/glew.h"
#include "GLFW/glfw3.h"
#include "SOIL2.h"

#ifndef COBJMACROS
#define COBJMACROS
#endif
#include <shobjidl.h>

#include "..\app\app_types.h"
#include "..\types.h"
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

// Сравнение строк без учёта регистра (ASCII)
static int prefs_str_icmp(const char * a, const char * b) {
    while (*a && *b) {
        char ca = *a, cb = *b;
        if (ca >= 'A' && ca <= 'Z') ca += 32;
        if (cb >= 'A' && cb <= 'Z') cb += 32;
        if (ca != cb) return (int)ca - (int)cb;
        a++; b++;
    }
    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

// Обрезать пробелы и табуляцию с начала и конца строки (модифицирует строку, возвращает указатель на начало)
static char * prefs_trim(char * s) {
    while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n') {
        s++;
    }

    size_t len = strlen(s);
    while (len > 0) {
        char c = s[len - 1];
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            s[--len] = '\0';
        } else {
            break;
        }
    }

    return s;
}

// Убрать комментарий, начинающийся с символа ';' вне двойных кавычек (в кавычках ';' — часть пути)
static void prefs_strip_comment(char * s) {
    bool in_quotes = false;
    for (char * p = s; *p; p++) {
        if (*p == '"') {
            in_quotes = !in_quotes;
        } else if (*p == ';' && !in_quotes) {
            *p = '\0';
            return;
        }
    }
}

// Проверить, является ли строка заголовком секции [name] (без учёта регистра)
static bool prefs_is_section(const char * line, const char * section_name) {
    char buf[512];
    strncpy(buf, line, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    char * t = prefs_trim(buf);
    size_t len = strlen(t);
    if (len < 2 || t[0] != '[' || t[len - 1] != ']') {
        return false;
    }

    t[len - 1] = '\0';
    char * name = prefs_trim(t + 1);
    return prefs_str_icmp(name, section_name) == 0;
}

// Строки INI-файла в памяти: общий буфер data + массив указателей на строки
typedef struct PrefsIniLines {
    char *  data;
    char ** lines;
    int     count;
} PrefsIniLines;

// Прочитать все строки текстового файла в память (NULL-терминированные, без \r и \n)
static PrefsIniLines prefs_read_lines(const char * file_path) {

    PrefsIniLines res = { NULL, NULL, 0 };

    FILE * f = fopen(file_path, "rb");
    if (f == NULL) {
        return res;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (size <= 0 || size > 16 * 1024 * 1024) {
        fclose(f);
        return res;
    }

    char * data = malloc((size_t)size + 1);
    if (data == NULL) {
        fclose(f);
        return res;
    }

    size_t read_size = fread(data, 1, (size_t)size, f);
    fclose(f);
    data[read_size] = '\0';

    // Учесть UTF-8 BOM при разборе (пропускаем BOM в начале первой строки)
    size_t offset = 0;
    if (read_size >= 3 && (unsigned char)data[0] == 0xEF && (unsigned char)data[1] == 0xBB && (unsigned char)data[2] == 0xBF) {
        offset = 3;
    }

    // Выделить с запасом массив указателей: максимум (количество \n + 1)
    int max_lines = 1;
    for (size_t i = offset; i < read_size; i++) {
        if (data[i] == '\n') max_lines++;
    }

    char ** lines = malloc(sizeof(char*) * (size_t)max_lines);
    if (lines == NULL) {
        free(data);
        return res;
    }

    int count = 0;
    size_t start = offset;
    for (size_t i = offset; i < read_size; i++) {
        if (data[i] == '\n') {
            data[i] = '\0';
            size_t l = strlen(data + start);
            if (l > 0 && data[start + l - 1] == '\r') data[start + l - 1] = '\0';
            lines[count++] = data + start;
            start = i + 1;
        }
    }
    if (start < read_size) {
        size_t l = strlen(data + start);
        if (l > 0 && data[start + l - 1] == '\r') data[start + l - 1] = '\0';
        lines[count++] = data + start;
    }

    res.data  = data;
    res.lines = lines;
    res.count = count;
    return res;

}

static void prefs_free_lines(PrefsIniLines * lines) {
    if (lines->lines != NULL) free(lines->lines);
    if (lines->data != NULL)  free(lines->data);
    lines->data  = NULL;
    lines->lines = NULL;
    lines->count = 0;
}

// Извлечь значение ключа из строки вида key = "value" ; comment (value возвращается в out_buf)
static bool prefs_parse_kv(const char * line, const char * expected_key, char * out_buf, size_t out_size) {

    char work[32768];
    strncpy(work, line, sizeof(work) - 1);
    work[sizeof(work) - 1] = '\0';

    // Комментарии ; игнорируем при поиске ключа (но учитываем кавычки)
    prefs_strip_comment(work);
    char * t = prefs_trim(work);

    char * eq = strchr(t, '=');
    if (eq == NULL) {
        return false;
    }

    *eq = '\0';
    char * key = prefs_trim(t);
    if (prefs_str_icmp(key, expected_key) != 0) {
        return false;
    }

    char * val = prefs_trim(eq + 1);
    size_t len = strlen(val);

    // Если значение в двойных кавычках — взять содержимое между первой и последней кавычкой
    if (len >= 1 && val[0] == '"') {
        char * closing = strrchr(val + 1, '"');
        if (closing != NULL) {
            *closing = '\0';
        }
        val = val + 1;
    }

    strncpy(out_buf, val, out_size - 1);
    out_buf[out_size - 1] = '\0';
    return true;

}

// Прочитать настройки из xr_viewer.ini (секция [settings]) при запуске программы
void load_preferences(Application * app) {

    char ini_path[MAX_PATH * 2];
    get_prefs_ini_path(app, ini_path, sizeof(ini_path));

    PrefsIniLines lines = prefs_read_lines(ini_path);
    bool in_settings = false;
    bool found = false;
    char value[32768];

    for (int i = 0; i < lines.count; i++) {

        char buf[32768];
        strncpy(buf, lines.lines[i], sizeof(buf) - 1);
        buf[sizeof(buf) - 1] = '\0';

        prefs_strip_comment(buf);
        char * t = prefs_trim(buf);

        if (t[0] == '[') {
            in_settings = prefs_is_section(t, "settings");
            continue;
        }

        if (!in_settings) {
            continue;
        }

        if (prefs_parse_kv(lines.lines[i], "textures_folder", value, sizeof(value))) {
            found = true;
            break;
        }

    }

    if (found) {
        set_textures_folder(app, value);
    }

    prefs_free_lines(&lines);

}

// Сохранить настройки в xr_viewer.ini (секция [settings]) — вызывается только по кнопке Save.
// Формат строки: textures_folder = "Путь" — всегда в двойных кавычках и с пробелами вокруг '='.
bool save_preferences(Application * app) {

    char ini_path[MAX_PATH * 2];
    get_prefs_ini_path(app, ini_path, sizeof(ini_path));

    const char * folder = (app->prefs.tex_folder != NULL) ? app->prefs.tex_folder : "";

    char new_line[32768 + 32];
    snprintf(new_line, sizeof(new_line), "textures_folder = \"%s\"", folder);

    PrefsIniLines lines = prefs_read_lines(ini_path);

    int replace_idx = -1;       // индекс строки с ключом textures_folder внутри [settings]
    int section_start = -1;     // индекс заголовка [settings]
    int section_end = -1;       // индекс строки, с которой начинается следующая секция (или count)
    bool in_settings = false;

    for (int i = 0; i < lines.count; i++) {

        char buf[32768];
        strncpy(buf, lines.lines[i], sizeof(buf) - 1);
        buf[sizeof(buf) - 1] = '\0';

        prefs_strip_comment(buf);
        char * t = prefs_trim(buf);

        if (t[0] == '[') {
            bool is_settings_hdr = prefs_is_section(t, "settings");
            if (is_settings_hdr) {
                section_start = i;
                section_end = -1;
                in_settings = true;
            } else {
                if (in_settings && section_end == -1) {
                    section_end = i;
                }
                in_settings = false;
            }
            continue;
        }

        if (in_settings && replace_idx == -1) {
            char dummy[32];
            if (prefs_parse_kv(lines.lines[i], "textures_folder", dummy, sizeof(dummy))) {
                replace_idx = i;
            }
        }

    }

    FILE * f = fopen(ini_path, "w");
    if (f == NULL) {
        prefs_free_lines(&lines);
        return false;
    }

    if (replace_idx >= 0) {

        // Секция [settings] и ключ найдены — заменить только эту строку, сохранив остальное содержимое
        for (int i = 0; i < lines.count; i++) {
            fprintf(f, "%s\n", (i == replace_idx) ? new_line : lines.lines[i]);
        }

    } else if (section_start >= 0) {

        // Секция [settings] есть, ключа нет — вставить новую строку в конец секции
        int insert_at = (section_end >= 0) ? section_end : lines.count;
        for (int i = 0; i < lines.count; i++) {
            if (i == insert_at) {
                fprintf(f, "%s\n", new_line);
            }
            fprintf(f, "%s\n", lines.lines[i]);
        }
        if (insert_at == lines.count) {
            fprintf(f, "%s\n", new_line);
        }

    } else {

        // Секции [settings] нет — дописать её в конец файла
        for (int i = 0; i < lines.count; i++) {
            fprintf(f, "%s\n", lines.lines[i]);
        }
        if (lines.count > 0) {
            fprintf(f, "\n");
        }
        fprintf(f, "[settings]\n%s\n", new_line);

    }

    bool ok = (ferror(f) == 0);
    fclose(f);

    prefs_free_lines(&lines);
    return ok;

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
