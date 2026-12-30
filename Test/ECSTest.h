#pragma once
#include "../OpenGl/include/core/ecs/coordinator/Coordinator.h"

#include <any>
#include <iostream>


namespace Test
{
	class ECSTest
	{
		bool CoordinatorTestGetEntity()
		{
			using namespace Engine::Core::ECS;
			Coordinator coordinator{};
			bool result{};

			result = coordinator.createEntity() == Entity{ 0 };
			result = coordinator.createEntity() == Entity{ 1 };
			result = coordinator.createEntity() == Entity{ 2 };

			return result;
		}

		bool CoordinatorTestRegisterComponent()
		{
			using namespace Engine::Core::ECS;

			struct TestComponent : ComponentBase
			{
				
			};

			Coordinator coordinator{};
			bool result{};
			result = coordinator.createEntity() == Entity{ 0 };
			
			coordinator.registerComponent<TestComponent>();
			result = coordinator.getComponentType<TestComponent>() == ComponentType{ 0 };
			return result;
		}
	public:
		void Run()
		{
			std::cout << "CoordinatorTestGetEntity: " << (CoordinatorTestGetEntity() ? "success" : "failed") << "\n";
			std::cout << "CoordinatorTestRegisterComponent: " << (CoordinatorTestRegisterComponent() ? "success" : "failed") << "\n";
		}
	};
}