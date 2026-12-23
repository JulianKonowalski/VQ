#include "vq/graphics/scene_graph/GeometryNode.hpp"

namespace vq::graphics::scene_graph {

/*----------------------------------------------------------------------------*/

GeometryNode::GeometryNode(core::resource::ResourceHandle<geometry::Geometry>&&
                               geometry_resource_handle,
                           const material::PhysicalMaterial& material,
                           const std::string& name)
    : INode(name),
      // m_geometry_resource_handle(std::move(geometry_resource_handle)),
      m_material(material) {}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::scene_graph
