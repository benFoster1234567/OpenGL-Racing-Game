#pragma once

#include <core/assets/AssetManager.h>
#include "../../core/ecs/coordinator/Coordinator.h"

namespace Engine::Infra {

	struct WindowInfo
	{
		float width, height;
	};

	class IRenderer
	{
	public:
		
		virtual void Initialize(const Engine::Core::ECS::Coordinator& coordinator, const Engine::Core::AssetManager& assetManager, const WindowInfo&) = 0;
		virtual void Render(const Engine::Core::ECS::Coordinator& coordinator, const WindowInfo&) = 0;

	};

}