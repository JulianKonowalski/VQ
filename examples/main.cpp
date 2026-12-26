#include <glad/glad.h>
#include <vq/core/resource/ResourceManager.hpp>
#include <vq/graphics/geometry/Geometry.hpp>
#include <vq/graphics/geometry/PlaneGeometry.hpp>
#include <vq/graphics/shader/Shader.hpp>
#include <vq/graphics/texture/Texture2D.hpp>
#include <vq/graphics/texture/TextureCubeMap.hpp>
#include <vq/graphics/transform/PerspectiveProjectionTransform.hpp>
#include <vq/graphics/transform/RotateTransform.hpp>
#include <vq/graphics/transform/ScaleTransform.hpp>
#include <vq/graphics/transform/TranslateTransform.hpp>
#include <vq/graphics/transform/ViewTransform.hpp>
#include <vq/io/Window.hpp>

/*----------------------------------------------------------------------------*/

static const std::string s_base_resource_path = VQ_RESOURCE_PATH;

static vq::graphics::transform::RotateTransform view_rotation;
static vq::graphics::transform::TranslateTransform view_translation;
static vq::graphics::transform::ViewTransform view_transform(view_rotation,
                                                             view_translation);

/*----------------------------------------------------------------------------*/

class WindowKeyHandler
    : public vq::core::event::EventHandler<vq::io::KeyEvent> {
  public:
    void handle(vq::io::KeyEvent& event) noexcept override {
        if (event.key == 256) { // GLFW KEY ESC
            event.window.close();
            event.set_handled();
        } else if (event.key == 87) { // GLFW KEY W
            view_translation.translate_on_axis(
                0.1f, view_transform.get_front_vector());
            event.set_handled();
        } else if (event.key == 65) { // GLFW KEY A
            view_translation.translate_on_axis(
                -0.1f, view_transform.get_right_vector());
            event.set_handled();
        } else if (event.key == 83) { // GLFW KEY S
            view_translation.translate_on_axis(
                -0.1f, view_transform.get_front_vector());
            event.set_handled();
        } else if (event.key == 68) { // GLFW KEY D
            view_translation.translate_on_axis(
                0.1f, view_transform.get_right_vector());
            event.set_handled();
        } else if (event.key == 82) { // GLFW KEY R
            auto& resource_manager =
                vq::core::resource::ResourceManager::get_instance();
            auto shader_handle =
                resource_manager.get_resource<vq::graphics::shader::Shader>(
                    "test_shader");
            if (shader_handle.is_valid()) {
                shader_handle.get().reload();
                event.set_handled();
            }
        }
    }
};

class WindowMouseHandler
    : public vq::core::event::EventHandler<vq::io::MouseDragEvent> {
  public:
    void handle(vq::io::MouseDragEvent& event) noexcept override {
        view_rotation.rotate_on_axis_degrees(0.05f * event.y_position_delta,
                                             view_transform.get_right_vector());
        view_rotation.rotate_on_axis_degrees(
            0.05f * event.x_position_delta,
            vq::graphics::transform::ITransform::s_world_up);
        event.set_handled();
    }
};

/*----------------------------------------------------------------------------*/

int main(void) {
    vq::io::Window window(
        vq::io::Window::WindowSpecification("VQ Example", 800, 600));
    WindowKeyHandler key_handler;
    WindowMouseHandler mouse_handler;

    window.make_current();
    window.attach_event_handler(key_handler);
    window.attach_event_handler(mouse_handler);

    auto& resource_manager =
        vq::core::resource::ResourceManager::get_instance();

    resource_manager.load_resource<vq::graphics::shader::Shader>(
        "test_shader",
        std::vector<vq::graphics::shader::Shader::ShaderSourceFile>({
            {s_base_resource_path + "shaders/passthrough.vert.glsl",
             vq::graphics::shader::Shader::ShaderSourceType::VERTEX},
            {s_base_resource_path + "shaders/passthrough.frag.glsl",
             vq::graphics::shader::Shader::ShaderSourceType::FRAGMENT},
        }));
    resource_manager.load_resource<vq::graphics::shader::Shader>(
        "skybox_shader",
        std::vector<vq::graphics::shader::Shader::ShaderSourceFile>(
            {{s_base_resource_path + "shaders/skybox.vert.glsl",
              vq::graphics::shader::Shader::ShaderSourceType::VERTEX},
             {s_base_resource_path + "shaders/skybox.frag.glsl",
              vq::graphics::shader::Shader::ShaderSourceType::FRAGMENT}}));
    resource_manager.load_resource<vq::graphics::texture::Texture2D>(
        "test_texture", s_base_resource_path + "textures/uv_test.png");
    resource_manager.load_resource<vq::graphics::texture::TextureCubeMap>(
        "skybox_texture", s_base_resource_path + "textures/skybox/right.jpg",
        s_base_resource_path + "textures/skybox/left.jpg",
        s_base_resource_path + "textures/skybox/top.jpg",
        s_base_resource_path + "textures/skybox/bottom.jpg",
        s_base_resource_path + "textures/skybox/front.jpg",
        s_base_resource_path + "textures/skybox/back.jpg");

    auto test_shader_handle =
        resource_manager.get_resource<vq::graphics::shader::Shader>(
            "test_shader");

    auto model_matrix_uniform =
        test_shader_handle.get().get_uniform<glm::mat4>("u_model_matrix");

    vq::graphics::transform::RotateTransform rotate_transform;
    vq::graphics::transform::TranslateTransform translate_transform;
    vq::graphics::transform::PerspectiveProjectionTransform
        projection_transform(
            40.0f, 100.0f, 0.01f,
            window.get_specification().width /
                static_cast<float>(window.get_specification().height));

    translate_transform.translate_on_axis(
        10.0f, vq::graphics::transform::ITransform::s_world_front);

    vq::graphics::geometry::Geometry geometry(
        vq::graphics::geometry::PlaneGeometry::create(2.0f, 2.0f, 1, 1));

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glDepthFunc(GL_LEQUAL);

    while (!window.should_close()) {
        window.update();

        glClearColor(0.0, 0.0, 0.0, 1.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        test_shader_handle.get().bind();
        model_matrix_uniform.set_value(
            projection_transform.get_transform_matrix() *
            view_transform.get_transform_matrix() *
            translate_transform.get_transform_matrix() *
            rotate_transform.get_transform_matrix());

        geometry.bind();
        glDrawElements(GL_TRIANGLES, geometry.get_indices_size(),
                       GL_UNSIGNED_INT, nullptr);

        vq::graphics::geometry::Geometry::unbind_all();
        vq::graphics::texture::Texture2D::unbind_all();
        vq::graphics::shader::Shader::unbind_all();
    }
}

/*----------------------------------------------------------------------------*/
