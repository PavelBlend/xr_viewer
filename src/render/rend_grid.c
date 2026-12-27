#pragma once

// Нарисовать одну половину оси (2 индекса, начиная с first_index):
// со своим цветом, если она включена. Для X и Z при выключенной галочке рисуется цветом сетки
// (так как центральные линии сетки в этих местах пропущены), для вертикальной оси Y замены сеткой нет.
static void render_axis_side(RenderContext * render_ctx, OverlayContext * overlay_ctx, uint32_t axis, uint32_t first_index, bool draw_side, const float * color) {
    bool is_y_axis = (axis == 1);

    if (draw_side) {
        glLineWidth(1.5f);
        glUniform3f(render_ctx->solidColorLoc, color[0], color[1], color[2]);
    } else if (!is_y_axis && overlay_ctx->draw_grid) {
        glLineWidth(1.0f);
        glUniform3f(render_ctx->solidColorLoc, render_ctx->grid_color[0], render_ctx->grid_color[1], render_ctx->grid_color[2]);
    } else {
        return;
    }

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
            render_axis_side(render_ctx, overlay_ctx, i, 0, overlay_ctx->draw_axis_x_neg, render_ctx->x_axis_neg_color);
            render_axis_side(render_ctx, overlay_ctx, i, 2, overlay_ctx->draw_axis_x_pos, render_ctx->x_axis_pos_color);

        } else if (i==1) {
            render_axis_side(render_ctx, overlay_ctx, i, 0, overlay_ctx->draw_axis_y_neg, render_ctx->y_axis_neg_color);
            render_axis_side(render_ctx, overlay_ctx, i, 2, overlay_ctx->draw_axis_y_pos, render_ctx->y_axis_pos_color);

        } else if (i==2) {
            render_axis_side(render_ctx, overlay_ctx, i, 0, overlay_ctx->draw_axis_z_neg, render_ctx->z_axis_neg_color);
            render_axis_side(render_ctx, overlay_ctx, i, 2, overlay_ctx->draw_axis_z_pos, render_ctx->z_axis_pos_color);

        } else  if (i==3 && overlay_ctx->draw_grid) {
            glLineWidth(1.0f);
            glUniform3f(render_ctx->solidColorLoc, render_ctx->grid_color[0], render_ctx->grid_color[1], render_ctx->grid_color[2]);
            glBindVertexArray(overlay_ctx->vao[i]);
            glDrawElements(GL_LINES, overlay_ctx->indices_count[i], GL_UNSIGNED_SHORT, 0);
        }

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    }

}
