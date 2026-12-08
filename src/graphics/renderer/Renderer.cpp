#include "vq/graphics/renderer/Renderer.hpp"

#include "vq/core/resource/ResourceManager.hpp"
#include "vq/graphics/scene_graph/GeometryNode.hpp"
#include "vq/graphics/scene_graph/WorldTransformNode.hpp"
#include "vq/graphics/shader/Shader.hpp"
#include "vq/graphics/texture/Texture2D.hpp"

#include <glad/glad.h>

namespace vq::graphics::renderer {

/*----------------------------------------------------------------------------*/

/** TODO: maybe move this to a globally accessible location */
static const std::string s_base_resource_path = VQ_RESOURCE_PATH;

static bool s_shader_initialized = false;

/*----------------------------------------------------------------------------*/

Renderer::Renderer(const int viewport_width, const int viewport_height)
    : m_viewport_width(viewport_width), m_viewport_height(viewport_height) {
    auto& resource_manager = core::resource::ResourceManager::get_instance();
    resource_manager.load_resource<shader::Shader>(
        "pbr_master_shader",
        std::vector<shader::Shader::ShaderSourceFile>({
            {s_base_resource_path + "shaders/pbr.vert.glsl",
             shader::Shader::ShaderSourceType::VERTEX},
            {s_base_resource_path + "shaders/pbr.frag.glsl",
             shader::Shader::ShaderSourceType::FRAGMENT},
        }));
}

/*----------------------------------------------------------------------------*/

/**
 * Again, that's just brute forcing through the entire scene and forward
 * rendering whatever the renderer stumbles upon...
 * TODO: implement render commands, some kind of culling, sorting by depth,
 * shader etc
 */
void Renderer::render(scene_graph::Scene& scene, camera::ICamera& camera) {
    static auto shader_handle =
        core::resource::ResourceManager::get_instance()
            .get_resource<shader::Shader>("pbr_master_shader");

    static auto noise_texture_handle =
        core::resource::ResourceManager::get_instance()
            .get_resource<texture::Texture2D>("blue_noise_map");

    if (!s_shader_initialized) {
        shader_handle.get().bind();
        int current_gl_program_id;
        glGetIntegerv(GL_CURRENT_PROGRAM, &current_gl_program_id);
        glUniform1i(glGetUniformLocation(current_gl_program_id, "u_albedo_map"),0);
        glUniform1i(glGetUniformLocation(current_gl_program_id, "u_normal_map"),1);
        glUniform1i(glGetUniformLocation(current_gl_program_id, "u_metallic_map"), 2);
        glUniform1i(glGetUniformLocation(current_gl_program_id, "u_roughness_map"), 3);
        glUniform1i(glGetUniformLocation(current_gl_program_id, "u_ambient_occlusion_map"), 4);
        glUniform1i(glGetUniformLocation(current_gl_program_id, "u_noise_map"), 5);
        shader_handle.get().unbind();
    }

    static auto camera_position_uniform =
        shader_handle.get().get_uniform<glm::vec3>("u_camera_position");
    static auto model_matrix_uniform =
        shader_handle.get().get_uniform<glm::mat4>("u_model_matrix");
    static auto camera_matrix_uniform =
        shader_handle.get().get_uniform<glm::mat4>("u_camera_matrix");

    auto traverse = [&](const auto self, scene_graph::INode* p_node,
                        glm::mat4 transform) -> void {
        if (auto* p_casted = dynamic_cast<scene_graph::GeometryNode*>(p_node)) {
            const auto& material = p_casted->get_material();
            const auto& geometry = p_casted->get_geometry();
            geometry.bind();
            material.bind();
            model_matrix_uniform.set_value(transform);
            glDrawElements(GL_TRIANGLES, geometry.get_indices_size(),
                           GL_UNSIGNED_INT, nullptr);
        } else if (auto* p_casted =
                       dynamic_cast<scene_graph::WorldTransformNode*>(p_node)) {
            transform *= p_casted->get_transform_matrix();
        }
        for (auto* p_child : p_node->get_children()) {
            self(self, p_child, transform);
        }
    };

    glViewport(0, 0, m_viewport_width, m_viewport_height);
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);
    shader_handle.get().bind();

    glActiveTexture(GL_TEXTURE5);
    noise_texture_handle.get().bind();

    int prog_id = 0;
    glGetIntegerv(GL_CURRENT_PROGRAM, &prog_id);
    glUniform2f(glGetUniformLocation(prog_id, "u_viewport_size"),
                static_cast<float>(m_viewport_width),
                static_cast<float>(m_viewport_height));
    glUniform1i(glGetUniformLocation(prog_id, "u_frame_index"), m_frame_index++);

    camera_position_uniform.set_value(
        camera.get_translate_transform().get_translation());
    camera_matrix_uniform.set_value(camera.get_camera_matrix());
    traverse(traverse, scene.get_root_node(), glm::mat4(1.0));
    shader_handle.get().unbind();
}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::renderer
