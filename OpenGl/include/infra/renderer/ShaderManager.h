#pragma once
#include <string_view>
#include "assets/GpuShader.h"


namespace Engine::Infra
{
	class ShaderManager
	{
	public:
		ShaderManager() = default;
		ShaderManager(const ShaderManager& other) = default;
		ShaderManager& operator = (const ShaderManager& other) = default;
		ShaderManager(ShaderManager&& other) = default;
		ShaderManager& operator = (ShaderManager&& other) = default;
		~ShaderManager() = default;

		void addFile(std::string_view fileName);
		uint16_t importShader(std::string_view vertexFile, std::string_view fragmentFile);

		GpuShader createShader(uint16_t id);


	};
}