#version 330 core 

/*----------------------------------------------------------------------------*/

in vec3 i_camera_position;   // in tangent space
in vec3 i_fragment_position; // in tangent space
in vec2 i_texture_coordinates;

/*----------------------------------------------------------------------------*/

void main() {
    gl_FragColor = vec4(i_texture_coordinates, 0.0, 1.0);
}

/*----------------------------------------------------------------------------*/