#pragma once
#include "../coordinator/System.h"
#include "../coordinator/Coordinator.h"
#include "../components/Hierarchy.h"
#include "../components/TransformComponent.h"

namespace Engine::Core::ECS
{

	class HandleHierarchyEntitiesSystem : public System
	{
	private:
		enum class VisitState : uint8_t
		{
			Waiting, Visiting, Visited
		};

		std::array<VisitState, MAX_ENTITIES> m_visitedStates{};

		void resetVisited()
		{
			m_visitedStates.fill(VisitState::Waiting);
		}

		//TODO: make this iterative? Also add a test! Make it so it doesn't inifinitely recurse.
		void updateEntityRecursive(Coordinator& coordinator, Entity entity)
		{
			if (m_visitedStates[entity] != VisitState::Waiting)
			{
				return;
			}

			m_visitedStates[entity] = VisitState::Visiting;


			auto& world = coordinator.getComponent<TransformComponent>(entity);

			EntityHierarchyChild* ehc = nullptr;
			if (!coordinator.tryGetComponent<EntityHierarchyChild>(entity, ehc))
			{
				m_visitedStates[entity] = VisitState::Visited;
				return;
			}

			TransformComponent* ptc = nullptr;
			if (!coordinator.tryGetComponent(ehc->m_parent, ptc))
			{
				m_visitedStates[entity] = VisitState::Visited;
				return;
			}

			updateEntityRecursive(coordinator, ehc->m_parent);
			world.m_transform.set(ptc->m_transform.matrix() * ehc->m_localTransform.matrix());
			m_visitedStates[entity] = VisitState::Visited;
		}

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
					//we calculate the local from the current world matrix...
					const glm::mat4& worldParent = ptc->m_transform.matrix();
					const glm::mat4& worldChild = tc.m_transform.matrix();

					glm::mat4 inverseWorldParent = glm::inverse(worldParent);

					ehc.m_localTransform = inverseWorldParent * worldChild;
				}
			}
		}

		void update(Coordinator& coordinator)
		{
			resetVisited();

			for (const auto& e : m_entities)
			{
				updateEntityRecursive(coordinator, e);
			}
		}

	};
}
