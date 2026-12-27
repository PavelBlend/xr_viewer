#pragma once

#include "..\format_ogf\ogf_verts.h"
#include "..\types.h"

// Тип отображаемого вектора вершин
#define VECTOR_NORMAL    0
#define VECTOR_TANGENT   1
#define VECTOR_BITANGENT 2

// Заполнить массив вершин отрезков: 2 вершины (начало и конец) на каждый вектор
void fill_vector_line_vertices(OgfVerts * verts, float length, int vector_kind, float * line_vertices) {

    uint32_t vert_index = 0;

    for (uint32_t i = 0; i < verts->count; i++) {

        float px, py, pz;
        float nx = 0.0f, ny = 0.0f, nz = 0.0f;

        if (verts->format == FVF_1L_SOC || verts->format == FVF_1L_CSCOP) {
            OgfVert1Link * v = &verts->verts_1_link[i];
            px = v->pos_x; py = v->pos_y; pz = v->pos_z;
            if (vector_kind == VECTOR_NORMAL)         { nx = v->nor_x; ny = v->nor_y; nz = v->nor_z; }
            else if (vector_kind == VECTOR_TANGENT)   { nx = v->tan_x; ny = v->tan_y; nz = v->tan_z; }
            else                                      { nx = v->bit_x; ny = v->bit_y; nz = v->bit_z; }
        } else if (verts->format == FVF_2L_SOC || verts->format == FVF_2L_CSCOP) {
            OgfVert2Link * v = &verts->verts_2_link[i];
            px = v->pos_x; py = v->pos_y; pz = v->pos_z;
            if (vector_kind == VECTOR_NORMAL)         { nx = v->nor_x; ny = v->nor_y; nz = v->nor_z; }
            else if (vector_kind == VECTOR_TANGENT)   { nx = v->tan_x; ny = v->tan_y; nz = v->tan_z; }
            else                                      { nx = v->bit_x; ny = v->bit_y; nz = v->bit_z; }
        } else if (verts->format == FVF_3L_CSCOP) {
            OgfVert3Link * v = &verts->verts_3_link[i];
            px = v->pos_x; py = v->pos_y; pz = v->pos_z;
            if (vector_kind == VECTOR_NORMAL)         { nx = v->nor_x; ny = v->nor_y; nz = v->nor_z; }
            else if (vector_kind == VECTOR_TANGENT)   { nx = v->tan_x; ny = v->tan_y; nz = v->tan_z; }
            else                                      { nx = v->bit_x; ny = v->bit_y; nz = v->bit_z; }
        } else if (verts->format == FVF_4L_CSCOP) {
            OgfVert4Link * v = &verts->verts_4_link[i];
            px = v->pos_x; py = v->pos_y; pz = v->pos_z;
            if (vector_kind == VECTOR_NORMAL)         { nx = v->nor_x; ny = v->nor_y; nz = v->nor_z; }
            else if (vector_kind == VECTOR_TANGENT)   { nx = v->tan_x; ny = v->tan_y; nz = v->tan_z; }
            else                                      { nx = v->bit_x; ny = v->bit_y; nz = v->bit_z; }
        } else {
            // У статических вершин (FVF_OGF) есть только нормаль, тангенс и битангенс не хранятся
            OgfVertStatic * v = &verts->verts_static[i];
            px = v->pos_x; py = v->pos_y; pz = v->pos_z;
            if (vector_kind == VECTOR_NORMAL) {
                nx = v->nor_x; ny = v->nor_y; nz = v->nor_z;
            }
        }

        // Нормализуем направление вектора, чтобы длина отрезка равнялась length
        float len = sqrtf(nx * nx + ny * ny + nz * nz);
        if (len > 0.0f) {
            nx /= len;
            ny /= len;
            nz /= len;
        } else {
            nx = ny = nz = 0.0f;
        }

        // Первая вершина ребра — позиция вершины меша
        line_vertices[vert_index + 0] = px;
        line_vertices[vert_index + 1] = py;
        line_vertices[vert_index + 2] = pz;

        // Вторая вершина ребра — конец вектора
        line_vertices[vert_index + 3] = px + nx * length;
        line_vertices[vert_index + 4] = py + ny * length;
        line_vertices[vert_index + 5] = pz + nz * length;

        vert_index += 6;

    }

}

// Сгенерировать (или обновить при смене длины) геометрию векторов вершин
void generate_vector_buffers(Application * app, int vector_kind, float length, GLuint* vaos, GLuint* vbos, uint32_t* vert_counts, uint32_t children_count) {

    if (app->file == NULL || vaos == NULL) {
        return;
    }

    OgfFile * ogf_file = (OgfFile*) app->file;

    for (uint32_t child_id = 0; child_id < children_count; child_id++) {

        OgfChild * ogf_child = &ogf_file->children[child_id];
        uint32_t count = ogf_child->verts->count;
        size_t data_size = sizeof(float) * 6 * (size_t)count;

        // Создать VAO и VBO один раз
        if (vaos[child_id] == 0) {

            glGenVertexArrays(1, &vaos[child_id]);
            glGenBuffers(1, &vbos[child_id]);

            glBindVertexArray(vaos[child_id]);
            glBindBuffer(GL_ARRAY_BUFFER, vbos[child_id]);

            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 12, (void*) 0);
            glEnableVertexAttribArray(0);

        } else {

            glBindVertexArray(vaos[child_id]);
            glBindBuffer(GL_ARRAY_BUFFER, vbos[child_id]);

        }

        // Заполнить данными отрезков (по 2 вершины на вектор)
        float * line_vertices = malloc(data_size);
        fill_vector_line_vertices(ogf_child->verts, length, vector_kind, line_vertices);

        glBufferData(GL_ARRAY_BUFFER, data_size, line_vertices, GL_DYNAMIC_DRAW);

        free(line_vertices);

        vert_counts[child_id] = count * 2;

    }

}

void generate_normals(Application * app) {
    generate_vector_buffers(
        app, VECTOR_NORMAL, app->overlay_ctx.normal_length,
        app->overlay_ctx.normals_vao, app->overlay_ctx.normals_vertex_buffers,
        app->overlay_ctx.normals_vertices_count, app->overlay_ctx.normals_children_count
    );
}

void generate_tangents(Application * app) {
    generate_vector_buffers(
        app, VECTOR_TANGENT, app->overlay_ctx.tangent_length,
        app->overlay_ctx.tangents_vao, app->overlay_ctx.tangents_vertex_buffers,
        app->overlay_ctx.tangents_vertices_count, app->overlay_ctx.tangents_children_count
    );
}

void generate_bitangents(Application * app) {
    generate_vector_buffers(
        app, VECTOR_BITANGENT, app->overlay_ctx.bitangent_length,
        app->overlay_ctx.bitangents_vao, app->overlay_ctx.bitangents_vertex_buffers,
        app->overlay_ctx.bitangents_vertices_count, app->overlay_ctx.bitangents_children_count
    );
}

// Освободить ресурсы OpenGL и память буферов одного набора векторов
void clear_vector_gl_data(GLuint ** vaos, GLuint ** vbos, uint32_t ** vert_counts, uint32_t * children_count) {

    if (*vaos != NULL) {
        for (uint32_t i = 0; i < *children_count; i++) {
            if ((*vaos)[i] != 0) {
                glDeleteVertexArrays(1, &(*vaos)[i]);
            }
            if ((*vbos)[i] != 0) {
                glDeleteBuffers(1, &(*vbos)[i]);
            }
        }
        free(*vaos);
        *vaos = NULL;
    }

    if (*vbos != NULL) {
        free(*vbos);
        *vbos = NULL;
    }

    if (*vert_counts != NULL) {
        free(*vert_counts);
        *vert_counts = NULL;
    }

    *children_count = 0;

}

// Освободить буферы всех векторов (нормали, тангенсы, битангенсы)
void clear_vectors_gl_data(OverlayContext * overlay_ctx) {

    clear_vector_gl_data(
        &overlay_ctx->normals_vao, &overlay_ctx->normals_vertex_buffers,
        &overlay_ctx->normals_vertices_count, &overlay_ctx->normals_children_count
    );

    clear_vector_gl_data(
        &overlay_ctx->tangents_vao, &overlay_ctx->tangents_vertex_buffers,
        &overlay_ctx->tangents_vertices_count, &overlay_ctx->tangents_children_count
    );

    clear_vector_gl_data(
        &overlay_ctx->bitangents_vao, &overlay_ctx->bitangents_vertex_buffers,
        &overlay_ctx->bitangents_vertices_count, &overlay_ctx->bitangents_children_count
    );

}
