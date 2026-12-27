#pragma once

#include <windows.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "..\app\app_types.h"
#include "..\string.c"
#include "..\app\open_file.c"

// Список имён (папок или файлов) для сортировки
typedef struct FbNameList {
    char ** items;
    int     count;
    int     cap;
} FbNameList;

static char fb_current_dir[32768];      // Текущий каталог в ANSI, всегда с завершающим '\' (для папок и корней дисков)
static bool fb_at_drives_root = false;  // Режим отображения списка дисков (уровень выше корней C:\, D:\ и т.д.)
static bool fb_initialized   = false;

static void fb_list_add(FbNameList * list, const char * name) {
    if (list->count >= list->cap) {
        int new_cap = (list->cap > 0) ? list->cap * 2 : 64;
        char ** new_items = realloc(list->items, sizeof(char*) * (size_t)new_cap);
        if (new_items == NULL) {
            return;
        }
        list->items = new_items;
        list->cap = new_cap;
    }

    char * copy = _strdup(name);
    if (copy != NULL) {
        list->items[list->count++] = copy;
    }
}

static void fb_list_free(FbNameList * list) {
    for (int i = 0; i < list->count; i++) {
        free(list->items[i]);
    }
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->cap = 0;
}

// Сравнение имён для алфавитной сортировки (без учёта регистра)
static int fb_name_compare(const void * a, const void * b) {
    const char * sa = *(const char * const *)a;
    const char * sb = *(const char * const *)b;

    while (*sa && *sb) {
        int ca = tolower((unsigned char)*sa);
        int cb = tolower((unsigned char)*sb);
        if (ca != cb) {
            return ca - cb;
        }
        sa++;
        sb++;
    }

    return (int)(unsigned char)*sa - (int)(unsigned char)*sb;
}

// Проверка, что имя файла заканчивается на .ogf (без учёта регистра)
static bool fb_is_ogf_file(const char * name) {
    size_t len = strlen(name);
    if (len < 5) {
        return false;
    }

    const char * ext = name + len - 4;
    const char * ref = ".ogf";

    for (int i = 0; i < 4; i++) {
        if (tolower((unsigned char)ext[i]) != tolower((unsigned char)ref[i])) {
            return false;
        }
    }

    return true;
}

// Сравнение двух строк без учёта регистра
static int fb_str_icmp(const char * a, const char * b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++; b++;
    }
    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

// Отрисовать окно File Browser
void draw_file_browser(Application * app) {

    if (!show_file_browser_window) {
        return;
    }

    // При первом показе открыть папку открываемой модели (argv[1])
    if (!fb_initialized) {
        if (app->file_path != NULL && app->file_path[0] != '\0') {
            char abs_path[32768];
            if (GetFullPathNameA(app->file_path, sizeof(abs_path), abs_path, NULL) == 0) {
                strncpy(abs_path, app->file_path, sizeof(abs_path) - 1);
                abs_path[sizeof(abs_path) - 1] = '\0';
            }

            char * last_sep = strrchr(abs_path, '\\');
            if (last_sep != NULL) {
                size_t dir_len = (size_t)(last_sep - abs_path) + 1;
                if (dir_len >= sizeof(fb_current_dir)) dir_len = sizeof(fb_current_dir) - 1;
                memcpy(fb_current_dir, abs_path, dir_len);
                fb_current_dir[dir_len] = '\0';
            } else {
                strncpy(fb_current_dir, ".\\", sizeof(fb_current_dir) - 1);
            }
        } else {
            // Файл не передан — открыть папку с исполняемым файлом
            strncpy(fb_current_dir, app->exe_dir, sizeof(fb_current_dir) - 1);
            fb_current_dir[sizeof(fb_current_dir) - 1] = '\0';
            size_t len = strlen(fb_current_dir);
            if (len > 0 && fb_current_dir[len - 1] != '\\') {
                if (len + 1 < sizeof(fb_current_dir)) {
                    fb_current_dir[len] = '\\';
                    fb_current_dir[len + 1] = '\0';
                }
            }
        }
        fb_at_drives_root = false;
        fb_initialized = true;
    }

    // Тип окна как у UV Viewer: плавающее, перемещаемое, с изменяемым размером и кнопкой закрытия
    igSetNextWindowSize((ImVec2){520.0f, 600.0f}, ImGuiCond_FirstUseEver);
    igSetNextWindowPos((ImVec2){220.0f, 60.0f}, ImGuiCond_FirstUseEver, (ImVec2){0.0f, 0.0f});

    if (igBegin("File Browser", &show_file_browser_window, ImGuiWindowFlags_None)) {

        // Верхняя кнопка перехода в родительскую папку (а выше корня диска — к списку дисков)
        if (igButton("Preview Folder", (ImVec2){0.0f, 0.0f})) {
            if (!fb_at_drives_root) {
                char tmp[32768];
                strncpy(tmp, fb_current_dir, sizeof(tmp) - 1);
                tmp[sizeof(tmp) - 1] = '\0';

                size_t len = strlen(tmp);
                while (len > 0 && tmp[len - 1] == '\\') {
                    tmp[--len] = '\0';
                }

                if (len <= 2) {
                    // Были в корне диска (например, D:\ -> D:) — показать список дисков
                    fb_at_drives_root = true;
                    fb_current_dir[0] = '\0';
                } else {
                    char * sep = strrchr(tmp, '\\');
                    if (sep != NULL) {
                        sep[1] = '\0';
                        strncpy(fb_current_dir, tmp, sizeof(fb_current_dir) - 1);
                        fb_current_dir[sizeof(fb_current_dir) - 1] = '\0';
                    } else {
                        fb_at_drives_root = true;
                        fb_current_dir[0] = '\0';
                    }
                }
            }
        }

        // Строка текущего пути под кнопкой
        if (fb_at_drives_root) {
            igText("This PC");
        } else {
            char * path_utf8 = ansi_to_utf8(fb_current_dir);
            if (path_utf8 != NULL) {
                igTextWrapped("%s", path_utf8);
                free(path_utf8);
            }
        }

        // Определить, какой файл сейчас открыт в программе (для выделения открытого файла)
        bool has_open_file_in_this_dir = false;
        const char * open_file_name = NULL;
        if (!fb_at_drives_root && app->file_path != NULL && app->file != NULL) {
            char open_abs[32768];
            if (GetFullPathNameA(app->file_path, sizeof(open_abs), open_abs, NULL) != 0) {
                char * sep = strrchr(open_abs, '\\');
                if (sep != NULL) {
                    sep[1] = '\0';
                    open_file_name = sep + 1;
                    if (fb_str_icmp(open_abs, fb_current_dir) == 0) {
                        has_open_file_in_this_dir = true;
                    }
                }
            }
        }

        if (fb_at_drives_root) {

            // Показать список доступных дисков (C, D, E, F и т.д.)
            DWORD drives = GetLogicalDrives();
            for (int i = 0; i < 26; i++) {
                if (!(drives & (1u << i))) {
                    continue;
                }

                char drive_root[4] = { (char)('A' + i), ':', '\\', '\0' };
                if (GetDriveTypeA(drive_root) == DRIVE_NO_ROOT_DIR) {
                    continue;
                }

                char label[32];
                snprintf(label, sizeof(label), "%c:##fb_drive_%d", (char)('A' + i), i);

                if (igSelectable_Bool(label, false, ImGuiSelectableFlags_None, (ImVec2){0.0f, 0.0f})) {
                    fb_current_dir[0] = (char)('A' + i);
                    fb_current_dir[1] = ':';
                    fb_current_dir[2] = '\\';
                    fb_current_dir[3] = '\0';
                    fb_at_drives_root = false;
                }
            }

        } else {

            // Получить содержимое текущей папки через Win32 FindFirstFile/FindNextFile
            FbNameList folders = { NULL, 0, 0 };
            FbNameList files   = { NULL, 0, 0 };

            char search_pattern[32768];
            snprintf(search_pattern, sizeof(search_pattern), "%s*", fb_current_dir);

            WIN32_FIND_DATAA find_data;
            HANDLE handle = FindFirstFileA(search_pattern, &find_data);

            if (handle != INVALID_HANDLE_VALUE) {
                do {
                    const char * name = find_data.cFileName;

                    // Пропустить служебные ссылки "." и ".."
                    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
                        continue;
                    }

                    if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                        fb_list_add(&folders, name);
                    } else if (fb_is_ogf_file(name)) {
                        // Добавляем только файлы .ogf
                        fb_list_add(&files, name);
                    }

                } while (FindNextFileA(handle, &find_data));

                FindClose(handle);
            }

            // Сортировка: сначала папки по алфавиту, потом файлы по алфавиту
            qsort(folders.items, (size_t)folders.count, sizeof(char*), fb_name_compare);
            qsort(files.items,   (size_t)files.count,   sizeof(char*), fb_name_compare);

            // 1. Папки
            for (int i = 0; i < folders.count; i++) {
                const char * folder_name = folders.items[i];
                char * name_utf8 = ansi_to_utf8(folder_name);
                char label[2048];
                snprintf(label, sizeof(label), "%s##fb_folder_%d", (name_utf8 != NULL) ? name_utf8 : folder_name, i);

                if (igSelectable_Bool(label, false, ImGuiSelectableFlags_None, (ImVec2){0.0f, 0.0f})) {
                    size_t cur_len = strlen(fb_current_dir);
                    size_t name_len = strlen(folder_name);
                    if (cur_len + name_len + 2 <= sizeof(fb_current_dir)) {
                        memcpy(fb_current_dir + cur_len, folder_name, name_len);
                        fb_current_dir[cur_len + name_len] = '\\';
                        fb_current_dir[cur_len + name_len + 1] = '\0';
                    }
                }

                if (name_utf8 != NULL) free(name_utf8);
            }

            // 2. Файлы *.ogf
            for (int i = 0; i < files.count; i++) {
                const char * file_name = files.items[i];
                char * name_utf8 = ansi_to_utf8(file_name);
                char label[2048];
                snprintf(label, sizeof(label), "%s##fb_file_%d", (name_utf8 != NULL) ? name_utf8 : file_name, i);

                bool is_selected = (has_open_file_in_this_dir && open_file_name != NULL && fb_str_icmp(open_file_name, file_name) == 0);

                if (igSelectable_Bool(label, is_selected, ImGuiSelectableFlags_None, (ImVec2){0.0f, 0.0f})) {
                    char full_path[32768];
                    size_t cur_len = strlen(fb_current_dir);
                    size_t name_len = strlen(file_name);
                    if (cur_len + name_len + 1 <= sizeof(full_path)) {
                        memcpy(full_path, fb_current_dir, cur_len);
                        memcpy(full_path + cur_len, file_name, name_len);
                        full_path[cur_len + name_len] = '\0';

                        // Открыть файл в программе (прежний файл закроется внутри open_ogf_file_path)
                        open_ogf_file_path(app, full_path);
                    }
                }

                if (name_utf8 != NULL) free(name_utf8);
            }

            fb_list_free(&folders);
            fb_list_free(&files);

        }

    }

    igEnd();

}
