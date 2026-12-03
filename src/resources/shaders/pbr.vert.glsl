#version 330 core

/*----------------------------------------------------------------------------*/

layout(location = 0) in vec3 l_position;
layout(location = 1) in vec3 l_normal;
layout(location = 2) in vec3 l_tangent;
layout(location = 3) in vec3 l_bitangent;
layout(location = 4) in vec2 l_texture_coordinates;

/*----------------------------------------------------------------------------*/

uniform vec3 u_camera_position;
uniform mat4 u_model_matrix;
uniform mat4 u_camera_matrix;

/*----------------------------------------------------------------------------*/

out vec3 i_camera_position;
out vec4 i_fragment_position_screen;
out vec3 i_fragment_position_tangent;
out vec2 i_texture_coordinates;

/*----------------------------------------------------------------------------*/

void main() {
    vec4 world_position = u_model_matrix * vec4(l_position, 1.0);
    mat3 TBN            = transpose(mat3(
        normalize(vec3(u_model_matrix * vec4(l_tangent, 0.0))),       
        normalize(vec3(u_model_matrix * vec4(l_bitangent, 0.0))),
        normalize(vec3(u_model_matrix * vec4(l_normal, 0.0)))
    ));

    gl_Position                 = u_camera_matrix * world_position;
    i_camera_position           = TBN * u_camera_position;
    i_fragment_position_screen  = gl_Position;
    i_fragment_position_tangent = TBN * world_position.xyz;
    i_texture_coordinates       = l_texture_coordinates;
}

/*----------------------------------------------------------------------------*/
