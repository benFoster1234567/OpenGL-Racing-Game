#pragma once
#include <GL/glew.h>
#include "assets/GpuShader.h"
#include "../../core/ecs/coordinator/Coordinator.h"


namespace Engine::Infra
{

	class RenderPass
	{
	public:
		RenderPass() = default;
		RenderPass(const RenderPass& other) = default;
		RenderPass& operator = (const RenderPass& other) = default;
		RenderPass(RenderPass&& other) = default;
		RenderPass& operator = (RenderPass&& other) = default;
		~RenderPass() = default;

		virtual void Initialize(Engine::Core::ECS::Coordinator& coordinator) = 0;
		virtual void Render(Engine::Core::ECS::Coordinator& coordinator) = 0;
	};

}