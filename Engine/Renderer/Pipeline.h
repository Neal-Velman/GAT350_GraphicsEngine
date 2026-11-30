#pragma once
#include "Resources/Resource.h"

#include <SDL3/SDL.h>
#include <vector>

namespace nu {
    class Shader;

    class Pipeline : public Resource {
    public:
        struct Settings {
            SDL_GPUPrimitiveType primitiveType =
                SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;

            SDL_GPURasterizerState rasterizer{
                .fill_mode = SDL_GPU_FILLMODE_FILL,
                .cull_mode = SDL_GPU_CULLMODE_BACK,
                .front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE
            };

            SDL_GPUDepthStencilState depthStencil{
                .compare_op = SDL_GPU_COMPAREOP_LESS,
                .enable_depth_test = true,
                .enable_depth_write = true
            };

            SDL_GPUColorTargetBlendState blend{};
        };
    public:
        ~Pipeline();

        bool Create(
            const Shader& vertexShader,
            const Shader& fragmentShader,
            SDL_GPUDevice* gpuDevice,
            SDL_Window* window);

        void AddVertexBuffer(uint32_t pitch);
        void AddVertexAttribute(uint32_t location, SDL_GPUVertexElementFormat format, uint32_t offset);

        void Read(const json::value_t& value);


        friend class Renderer;

    private:
        SDL_GPUDevice* m_gpuDevice = nullptr;
        SDL_GPUGraphicsPipeline* m_gpuPipeline = nullptr;

        std::vector<SDL_GPUVertexBufferDescription> m_vertexBufferDescriptions;
        std::vector<SDL_GPUVertexAttribute> m_vertexAttributes;

        SDL_GPUPrimitiveType m_primitiveType = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;

        Settings m_settings;
    };
}