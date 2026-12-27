#pragma once

// Отрисовать набор линий векторов заданным цветом и толщиной
void render_vector_lines(RenderContext * render_ctx, GLuint* vaos, uint32_t* vert_counts, uint32_t children_count, const float* color, float width) {

    if (vaos == NULL) {
        return;
    }

    // Линии, отсечение граней не нужно
    glDisable(GL_CULL_FACE);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glLineWidth(width);

    for (uint32_t child_id = 0; child_id < children_count; child_id++) {

        // Отключить текстуры
        glUniform1i(render_ctx->useTextureLoc, 0);

        // Отключить освещение
        glUniform1i(render_ctx->useShadelessLoc, 1);

        // Установить цвет линий
        glUniform3f(render_ctx->solidColorLoc, color[0], color[1], color[2]);

        glBindVertexArray(vaos[child_id]);

        // Отрисовка отрезков (2 вершины на каждый вектор)
        glDrawArrays(GL_LINES, 0, vert_counts[child_id]);

    }

    glLineWidth(1.0f);

}

void render_normals(RenderContext * render_ctx, OverlayContext * overlay_ctx) {

    if (overlay_ctx->draw_normals) {
        render_vector_lines(
            render_ctx,
            overlay_ctx->normals_vao,
            overlay_ctx->normals_vertices_count,
            overlay_ctx->normals_children_count,
            render_ctx->normals_color,
            overlay_ctx->normal_width
        );
    }

}

void render_tangents(RenderContext * render_ctx, OverlayContext * overlay_ctx) {

    if (overlay_ctx->draw_tangents) {
        render_vector_lines(
            render_ctx,
            overlay_ctx->tangents_vao,
            overlay_ctx->tangents_vertices_count,
            overlay_ctx->tangents_children_count,
            render_ctx->tangents_color,
            overlay_ctx->tangent_width
        );
    }

}

void render_bitangents(RenderContext * render_ctx, OverlayContext * overlay_ctx) {

    if (overlay_ctx->draw_bitangents) {
        render_vector_lines(
            render_ctx,
            overlay_ctx->bitangents_vao,
            overlay_ctx->bitangents_vertices_count,
            overlay_ctx->bitangents_children_count,
            render_ctx->bitangents_color,
            overlay_ctx->bitangent_width
        );
    }

}
