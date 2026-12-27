#pragma once

// Сгенерировать линии осей для координатной сетки
// Каждая ось состоит из двух отрезков: отрицательного (-len -> 0) и положительного (0 -> +len),
// чтобы их можно было рисовать с разными цветами
void generate_axis(OverlayContext* overlay_ctx, uint32_t axis) {

    // Количество вершин (по 2 на каждый из двух отрезков)
    uint32_t verts_count = 4;

    // Размер одной вершины
    size_t vert_size = sizeof(float) * 3;

    // Размер всех вершин оси
    size_t axis_verts_size = vert_size * (size_t)verts_count;

    // Создать вершины
    float* axis_vertices = calloc(verts_count, (size_t)vert_size);

    // Указать координаты концов отрезков (начала и середина в нуле уже заполнены нулями через calloc)
    axis_vertices[axis]       = -overlay_ctx->grid_size * overlay_ctx->grid_steps;  // v0: -len
    // v1: 0 (начало положительной половины — тоже 0)
    axis_vertices[axis + 9]   = +overlay_ctx->grid_size * overlay_ctx->grid_steps;  // v3: +len

    // Создать вершинный буфер для вершин оси
    glGenVertexArrays(1, &overlay_ctx->vao[axis]);
    glBindVertexArray(overlay_ctx->vao[axis]);

    glGenBuffers(1, &overlay_ctx->vertex_buffers[axis]);
    glBindBuffer(GL_ARRAY_BUFFER, overlay_ctx->vertex_buffers[axis]);

    glBufferData(GL_ARRAY_BUFFER, axis_verts_size, axis_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 12, (void*) 0);

    // Сгенерировать индексы: (0, 1) — отрицательный отрезок, (2, 3) — положительный отрезок
    size_t axis_indices_count = 4;
    size_t axis_indices_size = sizeof(uint16_t) * axis_indices_count;
    uint16_t axis_indices[4] = { 0, 1, 2, 3 };

    // Настройка атрибута позиции
    glEnableVertexAttribArray(0);

    // Создать индексный буфер для оси
    glGenBuffers(1, &overlay_ctx->index_buffers[axis]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, overlay_ctx->index_buffers[axis]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, axis_indices_size, axis_indices, GL_STATIC_DRAW);

    overlay_ctx->indices_count[axis] = (uint32_t)axis_indices_count;

    free(axis_vertices);

}
