#include "../../include/infra/renderer/RefactoredRenderer.h"

void Engine::Infra::RefactoredRenderer::Initialize(const Engine::Core::ECS::Coordinator& coordinator, const Engine::Core::AssetManager& assetManager, const WindowInfo& windowInfo)
{
	for (auto textureData : assetManager.textureList())
	{
		std::string textureName = textureData->name;
		Core::TextureId id = assetManager.getTextureId(textureName);

		cacheTexture(id, textureData);
		m_gpuTextureCache.get(id).get()->genTexture();
	}

	int c = 0;
	for (auto meshData : assetManager.meshList())
	{
		c++;
		meshData->recomputeNormalsAndTangents();
		std::cout << c << " meshes loaded!\n";
		std::string meshName = meshData->m_name;
		Core::MeshId id = assetManager.getMeshId(meshName);

		cacheMesh(id, meshData);
		m_gpuMeshCache.get(id)->genBuffers();
	}

	for (auto shaderData : assetManager.shaderList())
	{
		std::string shaderName = shaderData->name;
		Core::ShaderId id = assetManager.getShaderId(shaderName);

		cacheShader(id, shaderData);
		m_gpuShaderCache.get(id).get()->compileShaders();
	}
}
