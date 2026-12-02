#include "Renderer.h"
#include <cassert>
#include "Windows.h"
#include <iostream>
#include <vector>

namespace Craft
{
	Renderer* Renderer::instance = nullptr;

	Renderer::Renderer()
	{
		assert(!instance);
		instance = this;

		// 커서 반작이는거 거슬림
		CONSOLE_CURSOR_INFO info;
		info.dwSize = 1;
		info.bVisible = FALSE;
		SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
	}

	Renderer::~Renderer()
	{
		instance = nullptr;

		CONSOLE_CURSOR_INFO info;
		info.dwSize = 1;
		info.bVisible = TRUE;
		SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
	}

	void Renderer::Submit(const std::string& image, const Vector2& position, Color color, int sortingOrder)
	{
		RenderCommand command;
		command.image = image;
		command.position = position;
		command.color = color;
		command.sortingOrder = sortingOrder;

		renderQueue.emplace_back(command);
	}

	void Renderer::Draw()
	{
		Clear();

		DrawRenderQueue();

		Present();
	}

	Renderer& Renderer::Get()
	{
		assert(instance);
		return *instance;
	}

	void Renderer::Clear()
	{
		// 사형!
		system("cls");
	}

	void Renderer::DrawRenderQueue()
	{
		for (const RenderCommand& command : renderQueue)
		{
			// TODO: 이중버퍼 할거면 나아아아중에 순서 비교하는 부분
			
			// 1. 좌표 지정
			COORD coordinate;
			coordinate.X = static_cast<short>(command.position.x);
			coordinate.Y = static_cast<short>(command.position.y);
			SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coordinate);

			// 2. 색깔 지정
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), static_cast<WORD>(command.color));

			// 3. 출력
			std::cout << command.image;

			// 4. 색깔 복귀
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), static_cast<WORD>(Color::White));
		}

		// 큐 사형
		renderQueue.clear();
	}

	void Renderer::Present()
	{

	}
}