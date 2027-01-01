#pragma once
#include "../OpenGl/include/core/ecs/coordinator/Coordinator.h"
#include "Test.h"
#include <any>
#include <iostream>

TEST_CLASS(ECSTests)
{
public:
	TEST(CoordinatorTestGetEntity,
		{
			using namespace Engine::Core::ECS;
			Coordinator coordinator{};
			bool result{};
			ASSERT_TRUE(coordinator.createEntity() == Entity{ 0 });
			ASSERT_TRUE(coordinator.createEntity() == Entity{ 1 });
			ASSERT_TRUE(coordinator.createEntity() == Entity{ 2 }); 
		});

	TEST(CoordinatorTestRegisterComponent,
		{
			using namespace Engine::Core::ECS;

			struct TestComponent : ComponentBase {};

			Coordinator coordinator{};
			bool result{};
			result = coordinator.createEntity() == Entity{ 0 };
			coordinator.registerComponent<TestComponent>();

			ASSERT_TRUE(coordinator.getComponentType<TestComponent>() == ComponentType{ 0 });
		});
};