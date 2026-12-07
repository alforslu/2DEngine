#include "shapes.hpp"
#include "registry.hpp"

namespace core {
static EntityID create_shape(Registry &registry, ShapeType type,
                             TransformComponent transform,
                             ColorComponent color) {
    EntityID id = registry.create_entity();
    registry.add_component(id, transform);
    registry.add_component(id, color);
    registry.add_component(id, ShapeComponent{type});
    return id;
}

EntityID create_rectangle(Registry &registry, float x, float y, float width,
                          float height, ColorComponent color, int z,
                          float angle) {
    return create_shape(registry, ShapeType::Rectangle,
                        {x, y, width, height, angle, z}, color);
}

EntityID create_circle(Registry &registry, float x, float y, float diameter,
                       ColorComponent color, int z, float angle) {
    return create_shape(registry, ShapeType::Oval,
                        {x, y, diameter, diameter, angle, z}, color);
}

EntityID create_oval(Registry &registry, float x, float y, float width,
                     float height, ColorComponent color, int z, float angle) {
    return create_shape(registry, ShapeType::Oval,
                        {x, y, width, height, angle, z}, color);
}

EntityID create_triangle(Registry &registry, float x, float y, float width,
                         float height, ColorComponent color, int z,
                         float angle) {
    return create_shape(registry, ShapeType::Triangle,
                        {x, y, width, height, angle, z}, color);
}
} // namespace core
