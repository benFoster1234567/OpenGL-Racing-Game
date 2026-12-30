#pragma once

#include "../../../Transform.h"

#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>

#include "../coordinator/ECS.h"

namespace Engine::Core::ECS
{
	struct TransformComponent : public ComponentBase
	{
		Transform m_transform{};
	};
}