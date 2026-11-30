#version 330 core

/*----------------------------------------------------------------------------*/

layout(location = 0) in vec3 l_position;
layout(location = 1) in vec3 l_normal;
layout(location = 2) in vec3 l_tangent;
layout(location = 3) in vec3 l_bitangent;
layout(location = 4) in vec2 l_texture_coordinates;

/*----------------------------------------------------------------------------*/

uniform mat4 u_model_matrix;

/*----------------------------------------------------------------------------*/

out vec3 i_position;
out vec3 i_normal;
out vec2 i_tex_coord;

/*----------------------------------------------------------------------------*/

void main() {
    i_position = l_position;
    i_normal = l_normal;
    i_tex_coord = l_texture_coordinates;
    gl_Position = u_model_matrix * vec4(l_position, 1.0);
}

/*----------------------------------------------------------------------------*/
