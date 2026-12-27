#pragma once

// Нарисовать один из двух отрезков оси (2 индекса, начиная с first_index)
static void render_axis_segment(RenderContext * render_ctx, OverlayContext * overlay_ctx, uint32_t axis, uint32_t first_index, const float * color) {
    glUniform3f(render_ctx->solidColorLoc, color[0], color[1], color[2]);
    glBindVertexArray(overlay_ctx->vao[axis]);
    glDrawElements(GL_LINES, 2, GL_UNSIGNED_SHORT, (void*)(first_index * sizeof(uint16_t)));
}

void render_grid(RenderContext * render_ctx, OverlayContext * overlay_ctx) {

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glDisable(GL_CULL_FACE);

    for (uint32_t i=0; i<4; i++) {

        glUniform1i(render_ctx->useTextureLoc, 0);
        glUniform1i(render_ctx->useShadelessLoc, 1);

        if (i==0) {
            if (overlay_ctx->draw_axis_x) {    // положительное и отрицательное направления оси X
                glLineWidth(1.5f);
                render_axis_segment(render_ctx, overlay_ctx, i, 0, render_ctx->x_axis_neg_color);
                render_axis_segment(render_ctx, overlay_ctx, i, 2, render_ctx->x_axis_pos_color);
            } else if (overlay_ctx->draw_grid) {    // цвет сетки
                glLineWidth(1.0f);
                glUniform3f(render_ctx->solidColorLoc, render_ctx->grid_color[0], render_ctx->grid_color[1], render_ctx->grid_color[2]);
                glBindVertexArray(overlay_ctx->vao[i]);
                glDrawElements(GL_LINES, overlay_ctx->indices_count[i], GL_UNSIGNED_SHORT, 0);
            }

        } else if (i==1) {
            if (overlay_ctx->draw_axis_y) {    // положительное и отрицательное направления оси Y
                glLineWidth(1.5f);
                render_axis_segment(render_ctx, overlay_ctx, i, 0, render_ctx->y_axis_neg_color);
                render_axis_segment(render_ctx, overlay_ctx, i, 2, render_ctx->y_axis_pos_color);
            } else if (overlay_ctx->draw_grid) {    // цвет сетки
                glLineWidth(1.0f);
                glUniform3f(render_ctx->solidColorLoc, render_ctx->grid_color[0], render_ctx->grid_color[1], render_ctx->grid_color[2]);
                glBindVertexArray(overlay_ctx->vao[i]);
                glDrawElements(GL_LINES, overlay_ctx->indices_count[i], GL_UNSIGNED_SHORT, 0);
            }

        } else if (i==2) {
            if (overlay_ctx->draw_axis_z) {    // положительное и отрицательное направления оси Z
                glLineWidth(1.5f);
                render_axis_segment(render_ctx, overlay_ctx, i, 0, render_ctx->z_axis_neg_color);
                render_axis_segment(render_ctx, overlay_ctx, i, 2, render_ctx->z_axis_pos_color);
            } else if (overlay_ctx->draw_grid) {    // цвет сетки
                glLineWidth(1.0f);
                glUniform3f(render_ctx->solidColorLoc, render_ctx->grid_color[0], render_ctx->grid_color[1], render_ctx->grid_color[2]);
                glBindVertexArray(overlay_ctx->vao[i]);
                glDrawElements(GL_LINES, overlay_ctx->indices_count[i], GL_UNSIGNED_SHORT, 0);
            }

        } else  if (i==3 && overlay_ctx->draw_grid) {
            glLineWidth(1.0f);
            glUniform3f(render_ctx->solidColorLoc, render_ctx->grid_color[0], render_ctx->grid_color[1], render_ctx->grid_color[2]);
            glBindVertexArray(overlay_ctx->vao[i]);
            glDrawElements(GL_LINES, overlay_ctx->indices_count[i], GL_UNSIGNED_SHORT, 0);
        }

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    }

}
