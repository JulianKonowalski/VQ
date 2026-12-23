#pragma once

#include "vq/graphics/geometry/Geometry.hpp"

namespace vq::graphics::geometry {

/*----------------------------------------------------------------------------*/

class PlaneGeometry : public Geometry {
  public:
    PlaneGeometry(const float width, const float height,
                  const unsigned int width_segments,
                  const unsigned int height_segments);
    PlaneGeometry(PlaneGeometry&& other);
    PlaneGeometry(const PlaneGeometry& other);
    PlaneGeometry& operator=(PlaneGeometry&& other);
    PlaneGeometry& operator=(const PlaneGeometry& other);
};

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::geometry
