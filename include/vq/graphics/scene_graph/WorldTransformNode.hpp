#pragma once

#include "vq/graphics/scene_graph/INode.hpp"
#include "vq/graphics/transform/RotateTransform.hpp"
#include "vq/graphics/transform/ScaleTransform.hpp"
#include "vq/graphics/transform/TranslateTransform.hpp"

namespace vq::graphics::scene_graph {

/*----------------------------------------------------------------------------*/

class WorldTransformNode final : public INode {
  public:
    WorldTransformNode(const std::string& name);
    ~WorldTransformNode() override = default;

    WorldTransformNode(WorldTransformNode&& other)                 = delete;
    WorldTransformNode(const WorldTransformNode& other)            = delete;
    WorldTransformNode& operator=(WorldTransformNode&& other)      = delete;
    WorldTransformNode& operator=(const WorldTransformNode& other) = delete;

    inline transform::ScaleTransform& get_scale_transform();
    inline transform::RotateTransform& get_rotate_transform();
    inline transform::TranslateTransform& get_translate_transform();

    inline const transform::ScaleTransform& get_scale_transform() const;
    inline const transform::RotateTransform& get_rotate_transform() const;
    inline const transform::TranslateTransform& get_translate_transform() const;

    inline glm::mat4 get_transform_matrix();

  private:
    transform::ScaleTransform m_scale_transform;
    transform::RotateTransform m_rotate_transform;
    transform::TranslateTransform m_translate_transform;
};

/*----------------------------------------------------------------------------*/

inline transform::ScaleTransform& WorldTransformNode::get_scale_transform() {
    return m_scale_transform;
}

inline transform::RotateTransform& WorldTransformNode::get_rotate_transform() {
    return m_rotate_transform;
}

inline transform::TranslateTransform&
WorldTransformNode::get_translate_transform() {
    return m_translate_transform;
}

inline const transform::ScaleTransform&
WorldTransformNode::get_scale_transform() const {
    return m_scale_transform;
}

inline const transform::RotateTransform&
WorldTransformNode::get_rotate_transform() const {
    return m_rotate_transform;
}

inline const transform::TranslateTransform&
WorldTransformNode::get_translate_transform() const {
    return m_translate_transform;
}

inline glm::mat4 WorldTransformNode::get_transform_matrix() {
    return m_translate_transform.get_transform_matrix() *
           m_rotate_transform.get_transform_matrix() *
           m_scale_transform.get_transform_matrix();
}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::scene_graph
