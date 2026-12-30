#pragma once
#include <vector>
#include <memory>
#include "RenderPass.h"

namespace Engine::Infra
{
	class RenderPipeline 
	{
	public:
		RenderPipeline() = default;
		RenderPipeline(const RenderPipeline& other) = default;
		RenderPipeline& operator = (const RenderPipeline& other) = default;
		RenderPipeline(RenderPipeline&& other) = default;
		RenderPipeline& operator = (RenderPipeline&& other) = default;
		~RenderPipeline() = default;

		std::vector<std::unique_ptr<RenderPass>> m_renderPasses{};

	};
}