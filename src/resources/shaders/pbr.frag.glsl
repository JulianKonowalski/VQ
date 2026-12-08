#version 330 core

/*----------------------------------------------------------------------------*/

#define PI 3.1415926538

/*----------------------------------------------------------------------------*/

uniform sampler2D u_albedo_map;
uniform sampler2D u_normal_map;
uniform sampler2D u_metallic_map;
uniform sampler2D u_roughness_map;
uniform sampler2D u_ambient_occlusion_map;
uniform sampler2D u_noise_map;

uniform vec2 u_viewport_size;
uniform int u_frame_index;

/*----------------------------------------------------------------------------*/

in vec3 i_camera_position;           // in tangent space
in vec4 i_fragment_position_screen;
in vec3 i_fragment_position_tangent; // in tangent space
in vec2 i_texture_coordinates;

/*----------------------------------------------------------------------------*/

/** EXPERIMENT PARAMETERS */
const int   SPP            = 16;    // samples per pixel for after-shading
const int   FILTER_TYPE    = 0;     // 0 = FIS Gaussian, 1 = FRS Bilinear
const float GAUSSIAN_SIGMA = 0.5;   // Gaussian kernel width for FIS
const float UV_TILING      = 6.0;   // texture repetition factor
const bool  SPLIT_SCREEN   = true;  // left: before shading, right: after shading
const bool  ANIMATE_NOISE  = false; // animate blue noise across frames

/*----------------------------------------------------------------------------*/

vec2 procedural_blue_noise(vec2 pixel_coord, int sample_idx) {
    vec2 p = pixel_coord + float(sample_idx) * vec2(17.0, 31.0);
    float n1 = fract(52.9829189 * fract(dot(p, vec2(0.06711056, 0.00583715))));
    float n2 = fract(52.9829189 * fract(dot(p + vec2(41.0, 29.0), vec2(0.06711056, 0.00583715))));
    return vec2(n1, n2);
}

/*----------------------------------------------------------------------------*/

vec2 get_blue_noise_2d(int sample_idx) {
    ivec2 noise_size = textureSize(u_noise_map, 0);
    vec2 pixel_pos   = gl_FragCoord.xy;

    int total_step = sample_idx + (ANIMATE_NOISE ? u_frame_index * SPP : 0);
    vec2 r2_offset = fract(float(total_step) * vec2(0.7548776662, 0.5698402909));

    if (noise_size.x > 1 && noise_size.y > 1) {
        vec2 noise_uv  = (pixel_pos / vec2(noise_size)) + r2_offset;
        vec2 tex_noise = texture(u_noise_map, noise_uv).rg;
        return fract(tex_noise + r2_offset);
    }

    return procedural_blue_noise(pixel_pos, total_step);
}

/*----------------------------------------------------------------------------*/

vec2 fis_gaussian_uv(vec2 uv, vec2 tex_dims, float sigma, vec2 u) {
    float u1        = max(u.x, 1e-6);
    float mag       = sqrt(-2.0 * log(u1));
    vec2 box_muller = mag * vec2(cos(2.0 * PI * u.y), sin(2.0 * PI * u.y));
    vec2 offset     = sigma * box_muller;
    return uv + offset / tex_dims;
}

/*----------------------------------------------------------------------------*/

vec2 frs_bilinear_uv(vec2 uv, vec2 tex_dims, float u) {
    vec2 st   = uv * tex_dims - 0.5;
    vec2 base = floor(st);
    vec2 f    = st - base;

    if (u < f.x) {
        base.x += 1.0;
        u /= max(f.x, 1e-6);
    } else {
        u = (u - f.x) / max(1.0 - f.x, 1e-6);
    }

    if (u < f.y) {
        base.y += 1.0;
    }

    return (base + 0.5) / tex_dims;
}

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

vec3 evaluate_pbr(vec3 albedo, vec3 normal, float metallic, float roughness,
                  float ambient_occlusion, vec3 view_vector,
                  vec3 light_vector, vec3 point_light) {
    /** VECTORS */
    normal              = normalize(normal);
    vec3 halfway_vector = normalize(light_vector + view_vector);

    /** DOT PRODUCTS */
    float normal_dot_view  = max(dot(normal, view_vector), 0.0);
    float normal_dot_light = max(dot(normal, light_vector), 0.0);

    /** BRDF */
    vec3 F = schlick_approximation(
        mix(vec3(0.04), albedo, metallic),
        max(dot(view_vector, halfway_vector), 0.0)
    );
    float denominator = max(4.0 * normal_dot_light * normal_dot_view, 1e-4);
    vec3 color = (1.0 - F) * albedo / PI +
        F * GGX(roughness, max(dot(normal, halfway_vector), 0.0)) *
        geometry_smith(roughness, normal_dot_view) *
        geometry_smith(roughness, normal_dot_light) /
        denominator;

    return color * normal_dot_light * point_light * ambient_occlusion;
}

/*----------------------------------------------------------------------------*/

void main() {
    /** TODO: sample the cubemap for lighting */
    const vec3 point_light    = vec3(8.0);
    const vec3 light_position = vec3(4.0, 4.0, 4.0);

    vec3 view_vector  = normalize(i_camera_position - i_fragment_position_tangent);
    vec3 light_vector = normalize(light_position - i_fragment_position_tangent);

    /** SCREEN FOOTPRINT */
    vec2 tiled_uv      = i_texture_coordinates * UV_TILING;
    vec2 tex_dims      = vec2(textureSize(u_albedo_map, 0));
    vec2 max_footprint = vec2(32.0) / tex_dims;
    vec2 duv_dx        = clamp(dFdx(tiled_uv), -max_footprint, max_footprint);
    vec2 duv_dy        = clamp(dFdy(tiled_uv), -max_footprint, max_footprint);

    /** SPLIT SCREEN */
    bool use_before_shading = SPLIT_SCREEN && (u_viewport_size.x > 0.0) &&
                              (gl_FragCoord.x < u_viewport_size.x * 0.5);

    if (SPLIT_SCREEN && (u_viewport_size.x > 0.0) &&
        abs(gl_FragCoord.x - u_viewport_size.x * 0.5) < 1.5) {
        gl_FragColor = vec4(1.0, 0.85, 0.0, 1.0);
        return;
    }

    vec3 final_color;

    if (use_before_shading) {
        /** FILTERING BEFORE SHADING */
        vec3  avg_albedo            = vec3(0.0);
        vec3  avg_normal            = vec3(0.0);
        float avg_metallic          = 0.0;
        float avg_roughness         = 0.0;
        float avg_ambient_occlusion = 0.0;

        for (int y = 0; y < 4; ++y) {
            float fy = (float(y) + 0.5) * 0.25 - 0.5;
            for (int x = 0; x < 4; ++x) {
                float fx = (float(x) + 0.5) * 0.25 - 0.5;
                vec2 uv  = tiled_uv + fx * duv_dx + fy * duv_dy;

                avg_albedo            += texture(u_albedo_map, uv).xyz;
                avg_normal            += texture(u_normal_map, uv).xyz * 2.0 - 1.0;
                avg_metallic          += texture(u_metallic_map, uv).x;
                avg_roughness         += texture(u_roughness_map, uv).x;
                avg_ambient_occlusion += texture(u_ambient_occlusion_map, uv).x;
            }
        }

        float inv_samples = 1.0 / 16.0;
        final_color = evaluate_pbr(
            avg_albedo * inv_samples,
            avg_normal * inv_samples,
            avg_metallic * inv_samples,
            avg_roughness * inv_samples,
            avg_ambient_occlusion * inv_samples,
            view_vector, light_vector, point_light
        );
    } else {
        /** FILTERING AFTER SHADING */
        vec3 accumulated_color = vec3(0.0);

        for (int s = 0; s < SPP; ++s) {
            vec2 xi_screen = get_blue_noise_2d(s * 2);
            vec2 xi_filter = get_blue_noise_2d(s * 2 + 1);

            vec2 jittered_uv = tiled_uv
                             + (xi_screen.x - 0.5) * duv_dx
                             + (xi_screen.y - 0.5) * duv_dy;

            vec2 sampled_uv;
            if (FILTER_TYPE == 0) {
                sampled_uv = fis_gaussian_uv(jittered_uv, tex_dims, GAUSSIAN_SIGMA, xi_filter);
            } else {
                sampled_uv = frs_bilinear_uv(jittered_uv, tex_dims, xi_filter.x);
            }

            vec3  albedo            = texture(u_albedo_map, sampled_uv).xyz;
            vec3  normal            = texture(u_normal_map, sampled_uv).xyz * 2.0 - 1.0;
            float metallic          = texture(u_metallic_map, sampled_uv).x;
            float roughness         = texture(u_roughness_map, sampled_uv).x;
            float ambient_occlusion = texture(u_ambient_occlusion_map, sampled_uv).x;

            accumulated_color += evaluate_pbr(
                albedo, normal, metallic, roughness, ambient_occlusion,
                view_vector, light_vector, point_light
            );
        }

        final_color = accumulated_color / float(SPP);
    }

    gl_FragColor = vec4(final_color, 1.0);
}

/*----------------------------------------------------------------------------*/