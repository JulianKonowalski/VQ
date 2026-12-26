#include "vq/graphics/geometry/PlaneGeometry.hpp"

namespace vq::graphics::geometry {

/*----------------------------------------------------------------------------*/

PlaneGeometry::PlaneGeometry(const float width, const float height,
                             const unsigned int width_segments,
                             const unsigned int height_segments)
    : Geometry() {
    const size_t num_indices  = 6 * width_segments * height_segments;
    const size_t num_vertices = (width_segments + 1) * (height_segments + 1);

    std::vector<float> vertices(3 * num_vertices);
    std::vector<float> normals(3 * num_vertices);
    std::vector<float> tangents(3 * num_vertices);
    std::vector<float> bitangents(3 * num_vertices);
    std::vector<float> texture_coordinates(2 * num_vertices);
    std::vector<unsigned int> indices(num_indices);

    const float half_width  = width / 2.0f;
    const float half_height = height / 2.0f;
    const float dx          = width / static_cast<float>(width_segments);
    const float dy          = height / static_cast<float>(height_segments);

    for (int i = 0; i < height_segments + 1; ++i) {
        for (int j = 0; j < width_segments + 1; ++j) {
            const size_t vertex_index = i * (width_segments + 1) + j;

            vertices[3 * vertex_index + 0] = j * dx - half_width;
            vertices[3 * vertex_index + 1] = i * dy - half_height;
            vertices[3 * vertex_index + 2] = 0.0f;

            normals[3 * vertex_index + 0] = 0.0f;
            normals[3 * vertex_index + 1] = 0.0f;
            normals[3 * vertex_index + 2] = 1.0f;

            tangents[3 * vertex_index + 0] = 1.0f;
            tangents[3 * vertex_index + 1] = 0.0f;
            tangents[3 * vertex_index + 2] = 0.0f;

            bitangents[3 * vertex_index + 0] = 0.0f;
            bitangents[3 * vertex_index + 1] = 1.0f;
            bitangents[3 * vertex_index + 2] = 0.0f;

            texture_coordinates[2 * vertex_index + 0] = j * dx / width;
            texture_coordinates[2 * vertex_index + 1] = i * dy / height;

            if (i >= height_segments || j >= width_segments)
                continue;

            const size_t index_index     = vertex_index - i;
            indices[6 * index_index + 0] = vertex_index;
            indices[6 * index_index + 1] = vertex_index + 1;
            indices[6 * index_index + 2] =
                vertex_index + (width_segments + 1) + 1;
            indices[6 * index_index + 3] = vertex_index;
            indices[6 * index_index + 4] =
                vertex_index + (width_segments + 1) + 1;
            indices[6 * index_index + 5] = vertex_index + (width_segments + 1);
        }
    }

    this->set_attribute<Attribute::POSITION>(vertices);
    this->set_attribute<Attribute::NORMAL>(normals);
    this->set_attribute<Attribute::TANGENT>(tangents);
    this->set_attribute<Attribute::BITANGENT>(bitangents);
    this->set_attribute<Attribute::TEXTURE_COORDINATE>(texture_coordinates);
    this->set_indices(indices);
}

/*----------------------------------------------------------------------------*/

PlaneGeometry::PlaneGeometry(PlaneGeometry&& other)
    : Geometry(std::move(other)) {}

/*----------------------------------------------------------------------------*/

PlaneGeometry::PlaneGeometry(const PlaneGeometry& other) : Geometry(other) {}

/*----------------------------------------------------------------------------*/

PlaneGeometry& PlaneGeometry::operator=(PlaneGeometry&& other) {
    Geometry::operator=(std::move(other));
}

/*----------------------------------------------------------------------------*/

PlaneGeometry& PlaneGeometry::operator=(const PlaneGeometry& other) {
    Geometry::operator=(other);
}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::geometry
