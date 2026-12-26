#include "vq/graphics/geometry/Geometry.hpp"

#include <glad/glad.h>
#include <iostream>
#include <stdexcept>

namespace vq::graphics::geometry {

/*----------------------------------------------------------------------------*/

Geometry::Geometry() {
    glCreateVertexArrays(1, &m_vertex_array);
    if (!m_vertex_array)
        throw std::runtime_error("Failed to create a Vertex Array");

    glBindVertexArray(m_vertex_array);
    glCreateBuffers(1, &m_index_array);
    if (!m_index_array) {
        glDeleteVertexArrays(1, &m_vertex_array);
        throw std::runtime_error("Failed to create an Index Buffer");
    }

    glCreateBuffers(m_attributes.size(), m_attributes.data());
    for (auto attribute : m_attributes) {
        if (!attribute) {
            glDeleteVertexArrays(1, &m_vertex_array);
            glDeleteBuffers(1, &m_index_array);
            throw std::runtime_error(
                "Failed to create one of the Vertex Buffers");
        }
    }

    glBindBuffer(GL_ARRAY_BUFFER,
                 m_attributes[static_cast<uint8_t>(Attribute::POSITION)]);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, nullptr);

    glBindBuffer(GL_ARRAY_BUFFER,
                 m_attributes[static_cast<uint8_t>(Attribute::NORMAL)]);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, nullptr);

    glBindBuffer(GL_ARRAY_BUFFER,
                 m_attributes[static_cast<uint8_t>(Attribute::TANGENT)]);
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, nullptr);

    glBindBuffer(GL_ARRAY_BUFFER,
                 m_attributes[static_cast<uint8_t>(Attribute::BITANGENT)]);
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, nullptr);

    glBindBuffer(
        GL_ARRAY_BUFFER,
        m_attributes[static_cast<uint8_t>(Attribute::TEXTURE_COORDINATE)]);
    glEnableVertexAttribArray(4);
    glVertexAttribPointer(4, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, nullptr);

    glBindBuffer(GL_ARRAY_BUFFER, GL_NONE);
    glBindVertexArray(GL_NONE);
}

/*----------------------------------------------------------------------------*/

Geometry::Geometry(const std::vector<float>& vertices,
                   const std::vector<unsigned int>& indices,
                   const std::vector<float>& normals,
                   const std::vector<float>& tangents,
                   const std::vector<float>& bitangents,
                   const std::vector<float>& texture_coordinates)
    : Geometry() {
    this->set_attribute<Attribute::POSITION>(vertices);
    this->set_attribute<Attribute::NORMAL>(normals);
    this->set_attribute<Attribute::TANGENT>(tangents);
    this->set_attribute<Attribute::BITANGENT>(bitangents);
    this->set_attribute<Attribute::TEXTURE_COORDINATE>(texture_coordinates);
    this->set_indices(indices);
}

/*----------------------------------------------------------------------------*/

Geometry::Geometry(Geometry&& other) { *this = std::move(other); }

/*----------------------------------------------------------------------------*/

Geometry::Geometry(const Geometry& other) : Geometry() { *this = other; }

/*----------------------------------------------------------------------------*/

Geometry& Geometry::operator=(Geometry&& other) {
    this->unbind();

    glDeleteVertexArrays(1, &m_vertex_array);
    glDeleteBuffers(1, &m_index_array);
    glDeleteBuffers(m_attributes.size(), m_attributes.data());

    m_vertex_array       = other.m_vertex_array;
    m_index_array        = other.m_index_array;
    m_indices_size       = other.m_indices_size;
    other.m_vertex_array = 0;
    other.m_index_array  = 0;
    other.m_indices_size = 0;

    for (int i = 0; i < static_cast<uint8_t>(Attribute::ATTRIBUTE_COUNT); ++i) {
        m_attributes[i]       = other.m_attributes[i];
        m_attribute_sizes[i]  = other.m_attribute_sizes[i];
        other.m_attributes[i] = 0;
    }

    return *this;
}

/*----------------------------------------------------------------------------*/

Geometry& Geometry::operator=(const Geometry& other) {
    for (int i = 0; i < static_cast<uint8_t>(Attribute::ATTRIBUTE_COUNT); ++i) {
        glBindBuffer(GL_COPY_READ_BUFFER, other.m_attributes[i]);
        glBindBuffer(GL_COPY_WRITE_BUFFER, m_attributes[i]);
        glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0,
                            other.m_attribute_sizes[i] * sizeof(float));
        m_attribute_sizes[i] = other.m_attribute_sizes[i];
    }

    glBindBuffer(GL_COPY_READ_BUFFER, other.m_index_array);
    glBindBuffer(GL_COPY_WRITE_BUFFER, m_index_array);
    glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0,
                        other.m_indices_size * sizeof(unsigned int));
    m_indices_size = other.m_indices_size;

    glBindBuffer(GL_COPY_READ_BUFFER, GL_NONE);
    glBindBuffer(GL_COPY_WRITE_BUFFER, GL_NONE);

    return *this;
}

/*----------------------------------------------------------------------------*/

Geometry::~Geometry() {
    this->unbind();

    glDeleteVertexArrays(1, &m_vertex_array);
    glDeleteBuffers(1, &m_index_array);
    glDeleteBuffers(m_attributes.size(), m_attributes.data());
}

/*----------------------------------------------------------------------------*/

void Geometry::unbind_all() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, GL_NONE);
    glBindVertexArray(GL_NONE);
}

/*----------------------------------------------------------------------------*/

void Geometry::bind() const {
    glBindVertexArray(m_vertex_array);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_index_array);
}

/*----------------------------------------------------------------------------*/

void Geometry::unbind() const {
    int current_vertex_array;
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &current_vertex_array);
    if (current_vertex_array != m_vertex_array) {
        return;
    }

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, GL_NONE);
    glBindVertexArray(GL_NONE);
}

/*----------------------------------------------------------------------------*/

void Geometry::get_indices(std::vector<unsigned int>& data) const {
    int index_buffer_size;
    glGetBufferParameteriv(m_index_array, GL_BUFFER_SIZE, &index_buffer_size);
    data.resize(index_buffer_size);

    this->bind();
    glGetBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, index_buffer_size,
                       data.data());
    Geometry::unbind_all();
}

/*----------------------------------------------------------------------------*/

void Geometry::set_indices(const std::vector<unsigned int>& data) {
    this->bind();
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.size() * sizeof(unsigned int),
                 data.data(), GL_STATIC_DRAW);
    Geometry::unbind_all();
    m_indices_size = data.size();
}

/*----------------------------------------------------------------------------*/

void Geometry::download_attribute_data(std::vector<float>& data,
                                       Attribute attribute) const {
    int attribute_buffer_size;
    glGetBufferParameteriv(m_attributes[static_cast<uint8_t>(attribute)],
                           GL_BUFFER_SIZE, &attribute_buffer_size);
    data.resize(attribute_buffer_size);

    this->bind();
    glBindBuffer(GL_ARRAY_BUFFER,
                 m_attributes[static_cast<uint8_t>(attribute)]);
    glGetBufferSubData(GL_ARRAY_BUFFER, 0, attribute_buffer_size, data.data());
    glBindBuffer(GL_ARRAY_BUFFER, GL_NONE);
    Geometry::unbind_all();
}

/*----------------------------------------------------------------------------*/

void Geometry::upload_attribute_data(const std::vector<float>& data,
                                     Attribute attribute) {
    this->bind();
    glBindBuffer(GL_ARRAY_BUFFER,
                 m_attributes[static_cast<uint8_t>(attribute)]);
    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(),
                 GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, GL_NONE);
    Geometry::unbind_all();
}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::geometry
