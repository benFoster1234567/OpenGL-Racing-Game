#pragma once
#include "../coordinator/System.h"
#include "../coordinator/Coordinator.h"
#include "../components/Hierarchy.h"
#include "../components/TransformComponent.h"

namespace Engine::Core::ECS
{
	class HandleHierarchyEntitiesSystem : public System
	{
	public:
		void setup(Coordinator& coordinator)
		{
			for (const auto& e : m_entities)
			{
				TransformComponent& tc = coordinator.getComponent<TransformComponent>(e);
				EntityHierarchyChild& ehc = coordinator.getComponent<EntityHierarchyChild>(e);
				
				TransformComponent* ptc = nullptr;
				if (coordinator.tryGetComponent(ehc.m_parent, ptc))
				{
					const glm::mat4& ptcMatrix = ptc->m_transform.matrix();

				}
				
			}
		}

		void update(Coordinator& coordinator)
		{
			for (const auto& e : m_entities)
			{
				TransformComponent& tc = coordinator.getComponent<TransformComponent>(e);
				EntityHierarchyChild& ehc = coordinator.getComponent<EntityHierarchyChild>(e);


			}
		}
	};
}
