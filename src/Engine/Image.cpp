//
// Created by Joshua Audia on 3/26/26.
//

#include "Image.h"

#include "ImGui/imgui.h"
#include "ImGui/backends/imgui_impl_opengl3.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

namespace RayTracer {

    namespace Utils {

        static GLenum ImageFormatToGLInternalFormat(ImageFormat format)
        {
            switch (format)
            {
                case ImageFormat::RGBA:    return GL_RGBA8;
            }
            return 0;
        }

        static GLenum ImageFormatToGLDataFormat(ImageFormat format)
        {
            switch (format)
            {
                case ImageFormat::RGBA:    return GL_RGBA;
                case ImageFormat::RGBA32F: return GL_RGBA;
            }
            return 0;
        }

        static GLenum ImageFormatToGLDataType(ImageFormat format)
        {
            switch (format)
            {
                case ImageFormat::RGBA:    return GL_UNSIGNED_BYTE;
                case ImageFormat::RGBA32F: return GL_FLOAT;
            }
            return 0;
        }

    }

    // ── Constructors ──────────────────────────────────────────────────────────

    Image::Image(std::string_view path)
        : m_Filepath(path)
    {
        int width, height, channels;
        void* data = nullptr;

        if (stbi_is_hdr(m_Filepath.c_str()))
        {
            data = stbi_loadf(m_Filepath.c_str(), &width, &height, &channels, 4);
            m_Format = ImageFormat::RGBA32F;
        }
        else
        {
            data = stbi_load(m_Filepath.c_str(), &width, &height, &channels, 4);
            m_Format = ImageFormat::RGBA;
        }

        m_Width  = static_cast<uint32_t>(width);
        m_Height = static_cast<uint32_t>(height);

        AllocateMemory();
        SetData(data);
        stbi_image_free(data);
    }

    Image::Image(uint32_t width, uint32_t height, ImageFormat format, const void* data)
        : m_Width(width), m_Height(height), m_Format(format)
    {
        AllocateMemory();
        if (data)
            SetData(data);
    }

    Image::~Image()
    {
        Release();
    }

    // ── Private helpers ───────────────────────────────────────────────────────

    void Image::AllocateMemory()
    {
        glGenTextures(1, &m_TextureID);
        glBindTexture(GL_TEXTURE_2D, m_TextureID);

        // Filtering & wrapping — mirrors the Vulkan sampler settings
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        // Allocate GPU storage without uploading data yet
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            Utils::ImageFormatToGLInternalFormat(m_Format),
            static_cast<GLsizei>(m_Width),
            static_cast<GLsizei>(m_Height),
            0,
            Utils::ImageFormatToGLDataFormat(m_Format),
            Utils::ImageFormatToGLDataType(m_Format),
            nullptr
        );

        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Image::Release()
    {
        if (m_TextureID)
        {
            glDeleteTextures(1, &m_TextureID);
            m_TextureID = 0;
        }
    }

    // ── Public API ────────────────────────────────────────────────────────────

    void Image::SetData(const void* data)
    {
        glBindTexture(GL_TEXTURE_2D, m_TextureID);

        glTexSubImage2D(
            GL_TEXTURE_2D,
            0,                                               // mip level
            0, 0,                                            // x, y offset
            static_cast<GLsizei>(m_Width),
            static_cast<GLsizei>(m_Height),
            Utils::ImageFormatToGLDataFormat(m_Format),
            Utils::ImageFormatToGLDataType(m_Format),
            data
        );

        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Image::Resize(uint32_t width, uint32_t height)
    {
        if (m_TextureID && m_Width == width && m_Height == height)
            return;

        m_Width  = width;
        m_Height = height;

        Release();
        AllocateMemory();
    }

}