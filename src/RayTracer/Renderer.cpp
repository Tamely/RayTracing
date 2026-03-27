#include "Renderer.h"

#include "Engine/Random.h"

static uint32_t ConvertToRGBA(const glm::vec4& Color) {
    auto r = static_cast<uint8_t>(Color.r * 255.0f);
    auto g = static_cast<uint8_t>(Color.g * 255.0f);
    auto b = static_cast<uint8_t>(Color.b * 255.0f);
    auto a = static_cast<uint8_t>(Color.a * 255.0f);

    uint32_t Result = (a << 24) | (b << 16) | (g << 8) | r;
    return Result;
}

void Renderer::OnResize(uint32_t width, uint32_t height)
{
    if (m_FinalImage)
    {
        // No resize necessary
        if (m_FinalImage->GetWidth() == width && m_FinalImage->GetHeight() == height)
            return;

        m_FinalImage->Resize(width, height);
    }
    else
    {
        m_FinalImage = std::make_shared<RayTracer::Image>(width, height, RayTracer::ImageFormat::RGBA);
    }

    delete[] m_ImageData;
    m_ImageData = new uint32_t[width * height];
}

void Renderer::Render()
{
    for (uint32_t y = 0; y < m_FinalImage->GetHeight(); y++)
    {
        for (uint32_t x = 0; x < m_FinalImage->GetWidth(); x++)
        {
            glm::vec2 coord = { static_cast<float>(x) / static_cast<float>(m_FinalImage->GetWidth()), static_cast<float>(y) / static_cast<float>(m_FinalImage->GetHeight()) };
            coord = coord * 2.0f - 1.0f; // -1 -> 1

            glm::vec4 Color = PerPixel(coord);
            Color = glm::clamp(Color, 0.0f, 1.0f);
            m_ImageData[x + y * m_FinalImage->GetWidth()] = ConvertToRGBA(Color);
        }
    }

    m_FinalImage->SetData(m_ImageData);
}

float Renderer::LightDirectionX = -1.0f;
float Renderer::LightDirectionY = -1.0f;
float Renderer::LightDirectionZ = -1.0f;

glm::vec4 Renderer::PerPixel(glm::vec2 coord)
{
    static glm::vec3 RayOrigin(0.0f, 0.0f, 2.0f);
    glm::vec3 RayDirection(coord.x, coord.y, -1.0f);
    static float Radius = 0.5f;

    // (dx^2 + dy^2)t^2 + (2(oxdx + oydy))t + (ox^2 + oy^2 - r^2) = 0
    // where
    // o = ray origin
    // d = ray direction
    // r = radius
    // t = hit distance

    float a = glm::dot(RayDirection, RayDirection);
    float b = 2.0f * glm::dot(RayOrigin, RayDirection);
    static float c = glm::dot(RayOrigin, RayOrigin) - Radius * Radius;

    // Discrim
    // b^2 - 4ac

    float discriminant = b * b - 4.0f * a * c;
    if (discriminant < 0.0f) {
        return { 0.0f, 0.0f, 0.0f, 1.0f};
    }

    // Quadratic formula
    // -b +- sqrt(Discriminant) / 2a

    float t = (-b - glm::sqrt(discriminant)) / (2.0f * a);

    glm::vec3 HitPoint = RayOrigin + RayDirection * t;
    glm::vec3 Normal = glm::normalize(HitPoint);

    glm::vec3 LightDirection = glm::normalize(glm::vec3(LightDirectionX, LightDirectionY, LightDirectionZ));
    float LightIntensity = glm::max(glm::dot(Normal, -LightDirection), 0.0f);

    glm::vec3 SphereColor{ 1.0f, 0.0f, 0.0f };
    SphereColor *= LightIntensity;

    return glm::vec4(SphereColor, 1.0f);
}