#include "systems/render.hpp"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_surface.h"
#include "components.hpp"
#include "registry.hpp"
#include <algorithm>
#include <cmath>

namespace core::systems {
RenderSystem::RenderSystem(SDL_Renderer *renderer) : renderer(renderer) {
    // Square surface
    SDL_Surface *surface = SDL_CreateSurface(1, 1, SDL_PIXELFORMAT_RGBA32);
    if (surface) {
        SDL_FillSurfaceRect(surface, nullptr, 0xFFFFFFFF);

        // Upload to GPU
        white_pixel_texture =
            SDL_CreateTextureFromSurface(this->renderer, surface);

        // Not needed since info is on GPU
        SDL_DestroySurface(surface);
    }

    // Circular surface
    constexpr int size = 64;
    constexpr float radius = size * 0.5f;
    SDL_Surface *disk = SDL_CreateSurface(size, size, SDL_PIXELFORMAT_RGBA32);

    if (disk) {
        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                const float dx = x + 0.5f - radius;
                const float dy = y + 0.5f - radius;
                const Uint8 alpha =
                    dx * dx + dy * dy <= radius * radius ? 255 : 0;
                SDL_WriteSurfacePixel(disk, x, y, 255, 255, 255, alpha);
            }
        }
        disk_texture = SDL_CreateTextureFromSurface(renderer, disk);
        SDL_DestroySurface(disk);
        if (disk_texture) {
            SDL_SetTextureBlendMode(disk_texture, SDL_BLENDMODE_BLEND);
        }
    }
}

RenderSystem::~RenderSystem() {
    if (this->white_pixel_texture) {
        SDL_DestroyTexture(this->white_pixel_texture);
    }
    if (this->disk_texture) {
        SDL_DestroyTexture(this->disk_texture);
    }
}

static void draw_triangle(SDL_Renderer *renderer,
                          const TransformComponent &trans,
                          const ColorComponent &color) {

    const float half_w = trans.width * 0.5f;
    const float half_h = trans.height * 0.5f;
    const float center_x = trans.x + half_w;
    const float center_y = trans.y + half_h;

    const float radians = trans.angle * (3.14159265f / 180.0f);
    const float c = std::cos(radians);
    const float s = std::sin(radians);

    const SDL_FPoint offsets[] = {
        {0, -half_h},      // top
        {half_w, half_h},  // bottom right
        {-half_w, half_h}, // bottom left
    };
    const SDL_FColor tint{color.r / 255.0f, color.g / 255.0f, color.b / 255.0f,
                          color.a / 255.0f};

    SDL_Vertex vertices[3]{};
    for (int i = 0; i < 3; ++i) {
        const auto [x, y] = offsets[i];
        vertices[i].position = {center_x + x * c - y * s,
                                center_y + x * s + y * c};
        vertices[i].color = tint;
    }

    SDL_RenderGeometry(renderer, nullptr, vertices, 3, nullptr, 0);
}

void RenderSystem::draw(core::Registry &registry) {
    // Clear screen to black background
    SDL_SetRenderDrawColor(this->renderer, 0, 0, 0, 255);
    SDL_RenderClear(this->renderer);

    // Convert shape to triangles

    auto entities =
        registry.view<core::ColorComponent, core::TransformComponent,
                      core::ShapeComponent>();

    // Sort on z-val (biggest first)
    std::sort(entities.begin(), entities.end(), [&](EntityID a, EntityID b) {
        return registry.get_component<TransformComponent>(a).z <
               registry.get_component<TransformComponent>(b).z;
    });

    for (EntityID id : entities) {
        auto &trans = registry.get_component<core::TransformComponent>(id);
        auto &color = registry.get_component<core::ColorComponent>(id);
        auto &shape = registry.get_component<core::ShapeComponent>(id);

        if (shape.type == ShapeType::Triangle) {
            draw_triangle(renderer, trans, color);
            continue;
        }

        // Get the correct texture
        SDL_Texture *texture = shape.type == ShapeType::Oval
                                   ? this->disk_texture
                                   : this->white_pixel_texture;

        // All textures are rects
        SDL_FRect bounds = {trans.x, trans.y, trans.width, trans.height};

        // Setup rect texture
        SDL_SetTextureColorMod(texture, color.r, color.g, color.b);
        SDL_SetTextureAlphaMod(texture, color.a);

        // Draw texture
        SDL_RenderTextureRotated(this->renderer, texture, nullptr, &bounds,
                                 trans.angle, nullptr, SDL_FLIP_NONE);
    }

    // ----- TEXTURES -----

    // ----- PRESENT -----
    SDL_RenderPresent(this->renderer);
}

} // namespace core::systems
