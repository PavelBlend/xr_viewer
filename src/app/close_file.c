#pragma once

#include "app_types.h"
#include "..\types.h"
#include "..\file_formats.h"
#include "..\string.c"
#include "..\tex_io.c"
#include "..\overlay\overlay_normals.c"
#include "..\format_ogf\ogf_io.c"

// Закрыть текущий открытый файл и освободить всю связанную с ним память и ресурсы OpenGL
void close_current_file(Application * app) {

    RenderContext * render_ctx = &app->render_ctx;
    OverlayContext * overlay_ctx = &app->overlay_ctx;

    // 1. Освободить OpenGL-буферы мешей (VAO, VBO, EBO, текстуры) — сами шейдеры и сетку сцены не трогаем
    if (render_ctx->vao != NULL) {
        for (uint32_t i = 0; i < render_ctx->children_count; i++) {
            glDeleteVertexArrays(1, &render_ctx->vao[i]);
            if (render_ctx->vertex_buffers != NULL) {
                glDeleteBuffers(1, &render_ctx->vertex_buffers[i]);
            }
            if (render_ctx->index_buffers != NULL) {
                glDeleteBuffers(1, &render_ctx->index_buffers[i]);
            }
            if (render_ctx->textures != NULL && render_ctx->textures[i] != 0) {
                glDeleteTextures(1, &render_ctx->textures[i]);
            }
        }
        free(render_ctx->vao);
        render_ctx->vao = NULL;
    }

    if (render_ctx->vertex_buffers != NULL) {
        free(render_ctx->vertex_buffers);
        render_ctx->vertex_buffers = NULL;
    }

    if (render_ctx->index_buffers != NULL) {
        free(render_ctx->index_buffers);
        render_ctx->index_buffers = NULL;
    }

    if (render_ctx->indices_count != NULL) {
        free(render_ctx->indices_count);
        render_ctx->indices_count = NULL;
    }

    if (render_ctx->vertices_count != NULL) {
        free(render_ctx->vertices_count);
        render_ctx->vertices_count = NULL;
    }

    if (render_ctx->textures != NULL) {
        free(render_ctx->textures);
        render_ctx->textures = NULL;
    }

    if (render_ctx->meshes_color != NULL) {
        free(render_ctx->meshes_color);
        render_ctx->meshes_color = NULL;
    }

    render_ctx->children_count = 0;

    // Освободить кэш текстур (его GL-текстуры уже удалены выше)
    tex_cache_free();

    // 2. Освободить буферы наложений, привязанных к модели (bbox и векторы нормалей/тангенсов/битангенсов)
    if (overlay_ctx->bbox_vao != NULL) {
        for (uint32_t i = 0; i < overlay_ctx->bbox_children_count; i++) {
            glDeleteVertexArrays(1, &overlay_ctx->bbox_vao[i]);
            if (overlay_ctx->bbox_vertex_buffers != NULL) {
                glDeleteBuffers(1, &overlay_ctx->bbox_vertex_buffers[i]);
            }
            if (overlay_ctx->bbox_index_buffers != NULL) {
                glDeleteBuffers(1, &overlay_ctx->bbox_index_buffers[i]);
            }
        }
        free(overlay_ctx->bbox_vao);
        overlay_ctx->bbox_vao = NULL;
    }

    if (overlay_ctx->bbox_vertex_buffers != NULL) {
        free(overlay_ctx->bbox_vertex_buffers);
        overlay_ctx->bbox_vertex_buffers = NULL;
    }

    if (overlay_ctx->bbox_index_buffers != NULL) {
        free(overlay_ctx->bbox_index_buffers);
        overlay_ctx->bbox_index_buffers = NULL;
    }

    if (overlay_ctx->bbox_indices_count != NULL) {
        free(overlay_ctx->bbox_indices_count);
        overlay_ctx->bbox_indices_count = NULL;
    }

    overlay_ctx->bbox_children_count = 0;

    clear_vectors_gl_data(overlay_ctx);

    // 3. Освободить структуры OGF и загруженный буфер байтов файла
    free_ogf_file((OgfFile*) app->file);
    app->file = NULL;

    free_file_data(app->file_data);
    app->file_data = NULL;

    // Освободить копию строки пути к файлу
    if (app->file_path != NULL) {
        free(app->file_path);
        app->file_path = NULL;
    }
    app->file_type = FILE_NONE;

    // 4. Сбросить статистику модели и заголовок окна
    app->stats.total_vertices = 0;
    app->stats.total_indices = 0;

    if (app->window.window_title != NULL && strcmp(app->window.window_title, "X-Ray Viewer") != 0) {
        free(app->window.window_title);
    }
    app->window.window_title = "X-Ray Viewer";

    if (app->window.window_glfw != NULL) {
        glfwSetWindowTitle(app->window.window_glfw, app->window.window_title);
    }

}
