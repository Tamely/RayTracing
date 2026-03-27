//
// Created by Joshua Audia on 3/26/26.
//

#pragma once

#include "Engine/Image.h"

#include <memory>
#include <glm/glm.hpp>

class Renderer
{
public:
    Renderer() = default;

    void OnResize(uint32_t width, uint32_t height);
    void Render();

    std::shared_ptr<RayTracer::Image> GetFinalImage() const { return m_FinalImage; }
public:
    static float LightDirectionX;
    static float LightDirectionY;
    static float LightDirectionZ;
private:
    glm::vec4 PerPixel(glm::vec2 coord);
private:
    std::shared_ptr<RayTracer::Image> m_FinalImage;
    uint32_t* m_ImageData = nullptr;
};