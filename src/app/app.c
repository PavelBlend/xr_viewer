#pragma once

#include "app_types.h"
#include "..\file_formats.h"

#include "..\path_utils.c"
#include "..\cmd_utils.c"
#include "..\format_ogf\ogf_io.c"
#include "..\prefs\prefs_utils.c"

// Создать основную структуру программы
Application create_app(int argc, char* argv[]) {

    Application app;

    // Программа запущена
    app.running = true;

    // Вычислить абсолютный путь к exe файлу программы
    get_exe_dir(&app);

    // Установить настройки по-умолчанию и прочитать сохранённые настройки из xr_viewer.ini
    app.prefs.tex_folder = (char*)malloc(1);
    app.prefs.tex_folder[0] = '\0';
    app.prefs.tex_ext    = ".dds";

    load_preferences(&app);

    // Установить открытый файл по-умолчанию (пустой файл)
    app.file_type   = FILE_NONE;
    app.file        = NULL;
    app.file_path   = NULL;
    app.file_data   = NULL;

    // Обработать аргументы командной строки
    handle_arguments(&app, argc, argv);

    // Установить начальные параметры статистики
    app.stats.fps               = 0.0;
    app.stats.last_time         = 0.0;
    app.stats.total_vertices    = 0;
    app.stats.total_indices     = 0;

    return app;

}

// Освободить память программы
void free_mem(Application * app) {

    // Освободить память структуры файла
    free_ogf_file(app->file);
    app->file = NULL;

    // Освободить память данных файла
    free_file_data(app->file_data);
    app->file_data = NULL;

    if (app->file_path != NULL) {
        free(app->file_path);
        app->file_path = NULL;
    }

    // Освободить строку пути к папке текстур
    if (app->prefs.tex_folder != NULL) {
        free(app->prefs.tex_folder);
        app->prefs.tex_folder = NULL;
    }

}
