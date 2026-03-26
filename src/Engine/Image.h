//
// Created by Joshua Audia on 3/26/26.
//

#pragma once

#include <string>
#include <GLFW/glfw3.h>
#include "ImGui/imgui.h"

namespace RayTracer {

    enum class ImageFormat
    {
        None = 0,
        RGBA,
        RGBA32F
    };

    class Image
    {
    public:
        Image(std::string_view path);
        Image(uint32_t width, uint32_t height, ImageFormat format, const void* data = nullptr);
        ~Image();

        void SetData(const void* data);
        void Resize(uint32_t width, uint32_t height);

        uint32_t GetWidth()  const { return m_Width; }
        uint32_t GetHeight() const { return m_Height; }

        ImTextureID GetDescriptorSet() const { return static_cast<uintptr_t>(m_TextureID); }

    private:
        void AllocateMemory();
        void Release();

    private:
        uint32_t    m_Width  = 0;
        uint32_t    m_Height = 0;
        ImageFormat m_Format = ImageFormat::None;
        GLuint      m_TextureID = 0;
        std::string m_Filepath;
    };

}