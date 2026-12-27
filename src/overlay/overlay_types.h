#pragma once

typedef struct OverlayContext {

    GLuint*     vao;
    GLuint*     vertex_buffers;
    GLuint*     index_buffers;
    uint32_t*   indices_count;

    GLuint*     bbox_vao;
    GLuint*     bbox_vertex_buffers;
    GLuint*     bbox_index_buffers;
    uint32_t*   bbox_indices_count;
    uint32_t    bbox_children_count;

    GLuint*     normals_vao;
    GLuint*     normals_vertex_buffers;
    uint32_t*   normals_vertices_count;
    uint32_t    normals_children_count;

    GLuint*     tangents_vao;
    GLuint*     tangents_vertex_buffers;
    uint32_t*   tangents_vertices_count;
    uint32_t    tangents_children_count;

    GLuint*     bitangents_vao;
    GLuint*     bitangents_vertex_buffers;
    uint32_t*   bitangents_vertices_count;
    uint32_t    bitangents_children_count;

    GLuint*     vao_nav;
    GLuint*     nav_vertex_buffers;
    GLuint*     nav_index_buffers;
    GLuint*     nav_indices_count;

    int32_t     grid_steps;     // Количество линий в каждую сторону
    float       grid_size;      // Половина размера сетки

    float       point_size;     // размер точек
    float       edge_width;     // Толщина линий сетки
    float       normal_length;     // Длина линии нормали
    float       normal_width;      // Толщина линии нормали
    float       tangent_length;    // Длина линии тангенса
    float       tangent_width;     // Толщина линии тангенса
    float       bitangent_length;  // Длина линии битангенса
    float       bitangent_width;   // Толщина линии битангенса

    bool draw_faces;
    bool draw_edges;
    bool draw_points;
    bool draw_normals;
    bool draw_tangents;
    bool draw_bitangents;
    bool draw_bbox;
    bool draw_grid;
    bool draw_axis_x_pos;
    bool draw_axis_x_neg;
    bool draw_axis_y_pos;
    bool draw_axis_y_neg;
    bool draw_axis_z_pos;
    bool draw_axis_z_neg;
    bool draw_navigation_center;

} OverlayContext;
