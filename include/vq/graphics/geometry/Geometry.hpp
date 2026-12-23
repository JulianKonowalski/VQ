#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace vq::graphics::geometry {

/*----------------------------------------------------------------------------*/

class Geometry {
  public:
    enum class Attribute : uint8_t {
        POSITION = 0,
        NORMAL,
        TANGENT,
        BITANGENT,
        TEXTURE_COORDINATE,
        ATTRIBUTE_COUNT
    };

    Geometry();
    Geometry(const std::vector<float>& vertices,
             const std::vector<unsigned int>& indices,
             const std::vector<float>& normals             = {},
             const std::vector<float>& tangents            = {},
             const std::vector<float>& bitangents          = {},
             const std::vector<float>& texture_coordinates = {});
    Geometry(Geometry&& other);
    Geometry(const Geometry& other);
    Geometry& operator=(Geometry&& other);
    Geometry& operator=(const Geometry& other);

    ~Geometry();

    static void unbind_all();

    void bind() const;
    void unbind() const;

    template <Attribute AttributeType>
    inline size_t get_attribute_size() const;

    template <Attribute AttributeType>
    inline void get_attribute(std::vector<float>& data) const;

    template <Attribute AttributeType>
    inline void set_attribute(const std::vector<float>& data);

    inline size_t get_indices_size() const;
    void get_indices(std::vector<unsigned int>& data) const;
    void set_indices(const std::vector<unsigned int>& data);

  private:
    void download_attribute_data(std::vector<float>& data,
                                 Attribute attribute) const;

    void upload_attribute_data(const std::vector<float>& data,
                               Attribute attribute);

    std::array<size_t, static_cast<uint8_t>(Attribute::ATTRIBUTE_COUNT)>
        m_attribute_sizes{0};
    size_t m_indices_size = 0;
    std::array<unsigned int, static_cast<uint8_t>(Attribute::ATTRIBUTE_COUNT)>
        m_attributes{0};
    unsigned int m_vertex_array = 0;
    unsigned int m_index_array  = 0;
};

/*----------------------------------------------------------------------------*/

template <Geometry::Attribute AttributeType>
inline size_t Geometry::get_attribute_size() const {
    static_assert(AttributeType != Attribute::ATTRIBUTE_COUNT,
                  "AttributeType has to be a valid Geometry attribute type");
    return m_attribute_sizes[static_cast<uint8_t>(AttributeType)];
}

template <Geometry::Attribute AttributeType>
inline void Geometry::get_attribute(std::vector<float>& data) const {
    static_assert(AttributeType != Attribute::ATTRIBUTE_COUNT,
                  "AttributeType has to be a valid Geometry attribute type");
    this->download_attribute_data(data, AttributeType);
}

template <Geometry::Attribute AttributeType>
inline void Geometry::set_attribute(const std::vector<float>& data) {
    static_assert(AttributeType != Attribute::ATTRIBUTE_COUNT,
                  "AttributeType has to be a valid Geometry attribute type");
    this->upload_attribute_data(data, AttributeType);
    m_attribute_sizes[static_cast<uint8_t>(AttributeType)] = data.size();
}

inline size_t Geometry::get_indices_size() const { return m_indices_size; }

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::geometry
