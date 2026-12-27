#pragma once

#include "..\format_ogf\ogf_verts.h"
#include "..\types.h"

// Заполнить массив вершин отрезков нормалей: 2 вершины (начало и конец) на каждую нормаль
void fill_normals_vertices(OgfVerts * verts, float normal_length, float * line_vertices) {

    uint32_t vert_index = 0;

    for (uint32_t i = 0; i < verts->count; i++) {

        float px, py, pz;
        float nx, ny, nz;

        if (verts->format == FVF_1L_SOC || verts->format == FVF_1L_CSCOP) {
            OgfVert1Link * v = &verts->verts_1_link[i];
            px = v->pos_x; py = v->pos_y; pz = v->pos_z;
            nx = v->nor_x; ny = v->nor_y; nz = v->nor_z;
        } else if (verts->format == FVF_2L_SOC || verts->format == FVF_2L_CSCOP) {
            OgfVert2Link * v = &verts->verts_2_link[i];
            px = v->pos_x; py = v->pos_y; pz = v->pos_z;
            nx = v->nor_x; ny = v->nor_y; nz = v->nor_z;
        } else if (verts->format == FVF_3L_CSCOP) {
            OgfVert3Link * v = &verts->verts_3_link[i];
            px = v->pos_x; py = v->pos_y; pz = v->pos_z;
            nx = v->nor_x; ny = v->nor_y; nz = v->nor_z;
        } else if (verts->format == FVF_4L_CSCOP) {
            OgfVert4Link * v = &verts->verts_4_link[i];
            px = v->pos_x; py = v->pos_y; pz = v->pos_z;
            nx = v->nor_x; ny = v->nor_y; nz = v->nor_z;
        } else {
            OgfVertStatic * v = &verts->verts_static[i];
            px = v->pos_x; py = v->pos_y; pz = v->pos_z;
            nx = v->nor_x; ny = v->nor_y; nz = v->nor_z;
        }

        // Нормализуем направление нормали, чтобы длина отрезка равнялась normal_length
        float len = sqrtf(nx * nx + ny * ny + nz * nz);
        if (len > 0.0f) {
            nx /= len;
            ny /= len;
            nz /= len;
        }

        // Первая вершина ребра — позиция вершины меша
        line_vertices[vert_index + 0] = px;
        line_vertices[vert_index + 1] = py;
        line_vertices[vert_index + 2] = pz;

        // Вторая вершина ребра — конец нормали
        line_vertices[vert_index + 3] = px + nx * normal_length;
        line_vertices[vert_index + 4] = py + ny * normal_length;
        line_vertices[vert_index + 5] = pz + nz * normal_length;

        vert_index += 6;

    }

}

// Сгенерировать (или обновить при смене длины) геометрию нормалей вершин
void generate_normals(Application * app) {

    if (app->file == NULL) {
        return;
    }

    OverlayContext * overlay_ctx = &app->overlay_ctx;
    OgfFile * ogf_file = (OgfFile*) app->file;

    for (uint32_t child_id = 0; child_id < overlay_ctx->normals_children_count; child_id++) {

        OgfChild * ogf_child = &ogf_file->children[child_id];
        uint32_t count = ogf_child->verts->count;
        size_t data_size = sizeof(float) * 6 * (size_t)count;

        // Создать VAO и VBO один раз
        if (overlay_ctx->normals_vao[child_id] == 0) {

            glGenVertexArrays(1, &overlay_ctx->normals_vao[child_id]);
            glGenBuffers(1, &overlay_ctx->normals_vertex_buffers[child_id]);

            glBindVertexArray(overlay_ctx->normals_vao[child_id]);
            glBindBuffer(GL_ARRAY_BUFFER, overlay_ctx->normals_vertex_buffers[child_id]);

            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 12, (void*) 0);
            glEnableVertexAttribArray(0);

        } else {

            glBindVertexArray(overlay_ctx->normals_vao[child_id]);
            glBindBuffer(GL_ARRAY_BUFFER, overlay_ctx->normals_vertex_buffers[child_id]);

        }

        // Заполнить данными отрезков (по 2 вершины на нормаль)
        float * line_vertices = malloc(data_size);
        fill_normals_vertices(ogf_child->verts, overlay_ctx->normal_length, line_vertices);

        glBufferData(GL_ARRAY_BUFFER, data_size, line_vertices, GL_DYNAMIC_DRAW);

        free(line_vertices);

        overlay_ctx->normals_vertices_count[child_id] = count * 2;

    }

}

// Освободить ресурсы OpenGL и память буферов нормалей
void clear_normals_gl_data(OverlayContext * overlay_ctx) {

    if (overlay_ctx->normals_vao != NULL) {
        for (uint32_t i = 0; i < overlay_ctx->normals_children_count; i++) {
            if (overlay_ctx->normals_vao[i] != 0) {
                glDeleteVertexArrays(1, &overlay_ctx->normals_vao[i]);
            }
            if (overlay_ctx->normals_vertex_buffers[i] != 0) {
                glDeleteBuffers(1, &overlay_ctx->normals_vertex_buffers[i]);
            }
        }
        free(overlay_ctx->normals_vao);
        overlay_ctx->normals_vao = NULL;
    }

    if (overlay_ctx->normals_vertex_buffers != NULL) {
        free(overlay_ctx->normals_vertex_buffers);
        overlay_ctx->normals_vertex_buffers = NULL;
    }

    if (overlay_ctx->normals_vertices_count != NULL) {
        free(overlay_ctx->normals_vertices_count);
        overlay_ctx->normals_vertices_count = NULL;
    }

    overlay_ctx->normals_children_count = 0;

}
