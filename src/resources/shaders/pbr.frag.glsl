#version 330 core 

/*----------------------------------------------------------------------------*/

#define PI 3.1415926538

/*----------------------------------------------------------------------------*/

uniform sampler2D u_albedo_map;
uniform sampler2D u_normal_map;
uniform sampler2D u_metallic_map;
uniform sampler2D u_roughness_map;
uniform sampler2D u_ambient_occlusion_map;

/*----------------------------------------------------------------------------*/

in vec3 i_camera_position;   // in tangent space
in vec4 i_fragment_position_screen;
in vec3 i_fragment_position_tangent; // in tangent space
in vec2 i_texture_coordinates;

/*----------------------------------------------------------------------------*/

float GGX(float roughness, float normal_dot_halfway) {
    float alpha_squared = roughness * roughness * roughness * roughness;
    alpha_squared *= alpha_squared;
    float tmp = normal_dot_halfway * normal_dot_halfway * (alpha_squared - 1.0) + 1.0;
    return alpha_squared / (PI * tmp * tmp);
}

/*----------------------------------------------------------------------------*/

float geometry_smith(float roughness, float normal_dot_view) {
    float K = (roughness + 1.0) * (roughness + 1.0) * 0.125;
    return normal_dot_view / (normal_dot_view * (1.0 - K) + K);   
}

/*----------------------------------------------------------------------------*/

vec3 schlick_approximation(vec3 reflectivity, float view_dot_halfway) {
    float tmp = (1.0 - view_dot_halfway);
    tmp *= tmp;
    tmp *= tmp;
    tmp *= (1.0 - view_dot_halfway);
    return reflectivity + (1.0 - reflectivity) * tmp;
}

/*----------------------------------------------------------------------------*/

void main() {
    /** TODO: sample the cubemap for lighting */
    const vec3 point_light = vec3(8.0);
    const vec3 light_position = vec3(4.0, 4.0, 4.0);

    vec3 view_vector = normalize(i_camera_position - i_fragment_position_tangent);

    /** TEXTURES */
    vec3 albedo             = texture(u_albedo_map, i_texture_coordinates).xyz;
    vec3 normal             = texture(u_normal_map, i_texture_coordinates).xyz * 2.0 - 1.0;
    float metallic          = texture(u_metallic_map, i_texture_coordinates).x;
    float roughness         = texture(u_roughness_map, i_texture_coordinates).x;
    float ambient_occlusion = texture(u_ambient_occlusion_map, i_texture_coordinates).x;

    /** VECTORS */
    normal              = normalize(normal);
    vec3 light_vector   = normalize(light_position - i_fragment_position_tangent);
    vec3 halfway_vector = normalize(light_vector + view_vector);

    /** DOT PRODUCTS */
    float normal_dot_view   = max(dot(normal, view_vector), 0.0);
    float normal_dot_light  = max(dot(normal, light_vector), 0.0);

    /** BRDF */
    vec3 F = schlick_approximation(
        mix(vec3(0.04), albedo, metallic),
        max(dot(view_vector, halfway_vector), 0.0)
    );
    vec3 color = (1.0 - F) * albedo / PI +
        F * GGX(roughness, max(dot(normal, halfway_vector), 0.0)) *
        geometry_smith(roughness, normal_dot_view) *
        geometry_smith(roughness, normal_dot_light) /
        (4.0 * normal_dot_light * normal_dot_view);
        
    gl_FragColor = texture(u_albedo_map, i_fragment_position_screen.xy
                           / i_fragment_position_screen.w);
    // gl_FragColor = vec4(color * normal_dot_light * point_light * ambient_occlusion, 1.0);
}

/*----------------------------------------------------------------------------*/