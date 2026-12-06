#include "Engine.h"
#include "Level/Level.h"
#include "Core/Input.h"
#include "Render/Renderer.h"
#include <Windows.h>
#include <stdint.h>
#include <iostream>
#include <cassert>

namespace Craft
{
	Engine* Engine::instance = nullptr;

	Engine::Engine()
	{
		// 이미 존재한다면 뭔가 이상한거임
		assert(!instance);
		instance = this;

		// 입력 Boy 생성
		input = std::make_unique<Input>();

		// Render Boy 생성
		renderer = std::make_unique<Renderer>(Vector2(settings.width, settings.height));
	}

	Engine::~Engine()
	{
		instance = nullptr;
	}

	void Engine::Run()
	{
		// 하드웨어 타이머 쌀먹
		LARGE_INTEGER frequency;
		QueryPerformanceFrequency(&frequency); // 일단 성공한다고 가정

		LARGE_INTEGER counter;
		QueryPerformanceCounter(&counter); // 일단 성공한다고 가정

		// 프레임 시간 계산
		int64_t currentTime = counter.QuadPart;
		int64_t previousTime = currentTime;

		// 이걸 하지 않으니 3000FPS를 보게 됨 ㅠ
		float oneFrameTime = 1.0f / settings.frameRate; // 일단 임시로 120FPS, 나중에 파일로 빼야할듯

		while (!isQuit)
		{
			// 1. 입력을 받습니다.
			ProcessInput();

			// 1.5. 프레임 시간을 여기서 계산합니다.
			QueryPerformanceCounter(&counter);
			currentTime = counter.QuadPart;
			float deltaTime = static_cast<float>(currentTime - previousTime) / static_cast<float>(frequency.QuadPart);

			if (deltaTime >= oneFrameTime) {
				// 2. 레벨 초기화 이벤트를 호출합니다.
				OnInitialize();

				// 3. 레벨의 액터 초기화 이벤트를 호출합니다.
				BeginPlay();

				// 4. 레벨의 엑터 업데이트용 함수.
				Tick(deltaTime);

				// 5. 업데이트를 했으면 화면에 그립니다.
				Draw();

				// 누군가 레벨을 요청했다
				if (nextLevel)
				{
					// 기존 레벨 사형
					if (mainLevel)
					{
						mainLevel.reset();
					}

					// 이거 nextLevel을 mainLevel로 옮기고 nextLevel은 비워야함
					mainLevel = std::move(nextLevel);
					nextLevel.reset();
				}

				if (mainLevel)
				{
					mainLevel->ProcessAddAndDestroyActors();
				}

				// 6. 처리된 입력을 이전 프레임 입력으로 저장합니다.
				SavePreviousInputStates();

				// 7. 이전 프레임 시간을 현재 프레임으로 기록!
				previousTime = currentTime;
			}
		}
		
		// 8. 정리
		Shutdown();
	}

	void Engine::Quit()
	{
		isQuit = true;
	}

	Engine& Engine::Get()
	{
		// Null을 리턴할 수 없어
		assert(instance);
		
		return *instance;
	}

	void Engine::ProcessInput()
	{
		assert(input);

		input->ProcessInput();
	}

	void Engine::SavePreviousInputStates()
	{
		assert(input);
		input->SavePreviousStates();
	}

	void Engine::Shutdown()
	{
	}

	void Engine::OnInitialize()
	{		
		// 레벨에 이벤트 전달
		if (!mainLevel || mainLevel->HasInitialized())
		{
			return;
		}

		mainLevel->OnInitialized();
	}

	void Engine::BeginPlay()
	{
		// 레벨에 이벤트 전달
		if (!mainLevel)
		{
			return;
		}

		mainLevel->BeginPlay();
	}

	void Engine::Tick(float deltaTime)
	{
		//std::cout << "Delta Time: " << deltaTime << " | FPS: " << (1.0f / deltaTime) << "\n";
				// 레벨에 이벤트 전달
		if (!mainLevel)
		{
			return;
		}

		mainLevel->Tick(deltaTime);
	}

	void Engine::Draw()
	{
		// 레벨에 이벤트 전달
		if (!mainLevel)
		{
			return;
		}

		mainLevel->Draw();

		renderer->Draw();
	}
}	