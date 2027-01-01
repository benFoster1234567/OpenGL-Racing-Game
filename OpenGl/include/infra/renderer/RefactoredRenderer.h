#pragma once
#include "IRenderer.h"
#include "assets/GPUTexture.h"
#include "assets/GPUMesh.h"
#include "assets/GpuShader.h"



namespace Engine::Infra
{
	class RefactoredRenderer : public IRenderer
	{
	public:
		RefactoredRenderer() = default;

		void Initialize(const Engine::Core::ECS::Coordinator& coordinator
			, const Engine::Core::AssetManager& assetManager
			, const WindowInfo& windowInfo) override;

		void Render(const Engine::Core::ECS::Coordinator& coordinator
			, const WindowInfo&) override
		{

		}

	private:
		SparseSet<std::unique_ptr<GpuTexture>, Core::AssetIdMax, Core::AssetCapacity> m_gpuTextureCache{};
		SparseSet<std::unique_ptr<GpuMesh>, Core::AssetIdMax, Core::AssetCapacity> m_gpuMeshCache{};
		SparseSet<std::unique_ptr<GpuShader>, Core::AssetIdMax, Core::AssetCapacity> m_gpuShaderCache{};

		void cacheMesh(Core::MeshId meshId, Core::MeshData* meshData)
		{
			auto gpuMesh = std::make_unique<GpuMesh>(meshData);
			m_gpuMeshCache.insert(meshId, std::move(gpuMesh));
		}

		void cacheShader(Core::ShaderId shaderId, Core::ShaderData* shaderData)
		{
			auto gpuShader = std::make_unique<GpuShader>(shaderData);

			// Ensure newly cached shaders link their LightBlock uniform to UBO binding point 0
			GLuint blockIndex = glGetUniformBlockIndex(gpuShader->getId(), "LightBlock");
			if (blockIndex != GL_INVALID_INDEX)
			{
				glUniformBlockBinding(gpuShader->getId(), blockIndex, 0);
			}

			m_gpuShaderCache.insert(shaderId, std::move(gpuShader));
		}

		void cacheTexture(Core::TextureId textureId, Core::TextureData* textureData)
		{
			auto gpuTexture = std::make_unique<GpuTexture>(textureData);
			m_gpuTextureCache.insert(textureId, std::move(gpuTexture));
		}


	};
}
