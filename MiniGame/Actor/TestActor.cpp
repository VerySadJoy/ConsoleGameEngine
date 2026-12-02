#include "TestActor.h"
#include "Core\Input.h"
#include <iostream>
#include <Windows.h>

using namespace Craft;

void TestActor::Tick(float deltaTime)
{
	Actor::Tick(deltaTime);
	
	if (Input::Get().GetKeyDown(VK_ESCAPE))
	{
		std::cout << "[TestActor] Die.\n";
		QuitGame();
	}

	if (Input::Get().GetKey('A'))
	{
		std::cout << "A Presedd\n";
	}

	if (Input::Get().GetKeyUp('A'))
	{
		std::cout << "A No Pressed\n";
	}

	//std::cout << "[TestActor] Tick: " << deltaTime << " | FPS: " << (1.0f / deltaTime) << "\n";
}	
