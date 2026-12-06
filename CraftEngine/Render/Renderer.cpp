#include "Renderer.h"
#include "ScreenBuffer.h"
#include "Windows.h"
#include <cassert>
#include <iostream>
#include <vector>
#include <memory>

namespace Craft
{
	Renderer::Frame::Frame(int bufferCount)
	{
		charInfoArray = std::make_unique<CHAR_INFO[]>(bufferCount);
		sortingOrderArray = std::make_unique<int[]>(bufferCount);
	}

	Renderer::Frame::~Frame()
	{

	}

	void Renderer::Frame::Clear(const Vector2& screenSize)
	{
		const int width = screenSize.x;
		const int height = screenSize.y;

		for (int y = 0; y < height; ++y)
		{
			for (int x = 0; x < width; ++x)
			{
				// 2차원에서 1차원으로 주작하는 백준의 유서 깊은 알고리즘
				const int index = (y * width) + x;

				CHAR_INFO& info = charInfoArray[index];
				info.Char.AsciiChar = ' ';
				info.Attributes = 0;

				sortingOrderArray[index] = -1;
			}
		}
	}

	// -------------------------------------------------저는 벽입니다------------------------------------------------------
	
	Renderer* Renderer::instance = nullptr;

	Renderer::Renderer(const Vector2 screenSize) : screenSize(screenSize)
	{
		assert(!instance);
		instance = this;

		// 버퍼 생성
		screenBufferArray[0] = std::make_unique<ScreenBuffer>(screenSize);
		screenBufferArray[1] = std::make_unique<ScreenBuffer>(screenSize);
		screenBufferArray[0]->Clear();
		screenBufferArray[1]->Clear();
	
		// Default Buffer 설정
		SetConsoleActiveScreenBuffer(screenBufferArray[0]->GetScreenBuffer());
	
		const int bufferCount = screenSize.x * screenSize.y;
		frame = std::make_unique<Frame>(bufferCount);
		frame->Clear(screenSize);
	}

	Renderer::~Renderer()
	{
		instance = nullptr;

		SetConsoleActiveScreenBuffer(GetStdHandle(STD_OUTPUT_HANDLE));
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
		frame->Clear(screenSize);

		GetCurrentBuffer()->Clear();
	}

	void Renderer::DrawRenderQueue()
	{
		for (const RenderCommand& command : renderQueue)
		{
			// 그릴거 없으면 하지마
			if (command.image.empty())
			{
				continue;
			}

			// y가 이상한대 그리면 안댐
			if (command.position.y < 0 || command.position.y > screenSize.y - 1)
			{
				continue;
			}

			const int length = static_cast<int>(command.image.length());
			const int startX = command.position.x;  // Actor의 위치
			const int endX = startX + length - 1;

			// x가 이상한대 그리면 안댐
			if (endX < 0 || startX > screenSize.x - 1)
			{
				continue;
			}

			// 실제 보여줄 글자의 시작 위치랑 마지막 위치 계산
			const int visibleStart = startX < 0 ? 0 : startX;
			const int visibleEnd = endX >= screenSize.x ? screenSize.x - 1 : endX;

			for (int i = visibleStart; i <= visibleEnd; ++i)
			{
				const int sourceIndex = i - startX;

				const int index = (command.position.y * screenSize.x) + i;

				if (frame->sortingOrderArray[index] > command.sortingOrder)
				{
					continue;
				}

				frame->charInfoArray[index].Char.AsciiChar = command.image[sourceIndex];
				frame->charInfoArray[index].Attributes = static_cast<WORD>(command.color);
				frame->sortingOrderArray[index] = command.sortingOrder;
			}
		}

		// 버퍼에 배열 기록
		GetCurrentBuffer()->Draw(frame->charInfoArray.get());

		// 큐 사형
		renderQueue.clear();

		SetConsoleTextAttribute(GetCurrentBuffer()->GetScreenBuffer(), static_cast<WORD>(Color::White));
	}

	void Renderer::Present()
	{
		// 버퍼 교체!
		SetConsoleActiveScreenBuffer(GetCurrentBuffer()->GetScreenBuffer());

		// 버퍼 번호 교환
		backBufferIndex = 1 - backBufferIndex;
	}

	const ScreenBuffer* const Renderer::GetCurrentBuffer() const
	{
		return screenBufferArray[backBufferIndex].get();
	}
}