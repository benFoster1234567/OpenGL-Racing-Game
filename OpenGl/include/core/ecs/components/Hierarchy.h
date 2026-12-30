#pragma once

#include "../coordinator/ECS.h"
#include "../../../Transform.h"

#include <vector>
#include <glm/ext/matrix_float4x4.hpp>

namespace Engine::Core::ECS
{
	class EntityHierarchyChild : public ComponentBase
	{
	public:
		Entity m_parent{};
		bool m_parentHasTransform{};
		Transform m_localTransform{};
	};
}
