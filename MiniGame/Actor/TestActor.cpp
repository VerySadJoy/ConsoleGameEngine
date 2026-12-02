#include "TestActor.h"
#include "Core/Input.h"
#include <iostream>
#include <Windows.h>

using namespace Craft;

TestActor::TestActor() : Actor("@", Vector2(2, 2), Color::SuperWhite)
{
	sortingOrder = 5;
}

void TestActor::Tick(float deltaTime)
{
	Actor::Tick(deltaTime);
	
	if (Input::Get().GetKeyDown(VK_ESCAPE))
	{
		std::cout << "[TestActor] Die.\n";
		QuitGame();
	}


	// 임시 화면은 40정도 일단 하드코딩
	if (Input::Get().GetKey(VK_LEFT) && position.x > 0)
	{
		position.x--;
	}
	if (Input::Get().GetKey(VK_RIGHT) && position.x < 40)
	{
		position.x++;
	}
	if (Input::Get().GetKey(VK_UP) && position.y > 0)
	{
		position.y--;
	}
	if (Input::Get().GetKey(VK_DOWN) && position.y < 40)
	{
		position.y++;
	}
}


