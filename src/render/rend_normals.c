#pragma once

void render_normals(RenderContext * render_ctx, OverlayContext * overlay_ctx) {

    if (overlay_ctx->draw_normals && overlay_ctx->normals_vao != NULL) {

        // Нормали — линии, отсечение граней не нужно
        glDisable(GL_CULL_FACE);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        glLineWidth(overlay_ctx->normal_width);

        for (uint32_t child_id = 0; child_id < render_ctx->children_count; child_id++) {

            // Отключить текстуры
            glUniform1i(render_ctx->useTextureLoc, 0);

            // Отключить освещение
            glUniform1i(render_ctx->useShadelessLoc, 1);

            // Установить цвет нормалей
            glUniform3f(
                render_ctx->solidColorLoc,
                render_ctx->normals_color[0],
                render_ctx->normals_color[1],
                render_ctx->normals_color[2]
            );

            glBindVertexArray(overlay_ctx->normals_vao[child_id]);

            // Отрисовка отрезков нормалей (2 вершины на каждую нормаль)
            glDrawArrays(GL_LINES, 0, overlay_ctx->normals_vertices_count[child_id]);

        }

        glLineWidth(1.0f);

    }

}
