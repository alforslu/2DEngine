#pragma once

#include "components.hpp"
#include "engine.hpp"

namespace core {
class Registry;

// x and y locate the top-left corner of the shape's bounds. Angles are in
// degrees.
EntityID create_rectangle(Registry &registry, float x, float y, float width,
                          float height, ColorComponent color, int z = 0,
                          float angle = 0.0f);

EntityID create_circle(Registry &registry, float x, float y, float diameter,
                       ColorComponent color, int z = 0, float angle = 0.0f);

EntityID create_oval(Registry &registry, float x, float y, float width,
                     float height, ColorComponent color, int z = 0,
                     float angle = 0.0f);

EntityID create_triangle(Registry &registry, float x, float y, float width,
                         float height, ColorComponent color, int z = 0,
                         float angle = 0.0f);
} // namespace core
