#pragma once

#include "Core/Core.h"
#include <memory>

namespace Craft
{
	// Compile Time 쌀먹을 위해 Forward Declaration
	class Level;
	class Input;
	class Renderer;

	class CRAFT_API Engine
	{
		// 뭔가 나중에 파일로 관리할 수 있으면 좋을 것 같음
		struct EngineSettings
		{
			float frameRate = 0.0f; // 기본 프레임 레이트

			// 화면 크기
			int width = 0;
			int height = 0;
		};

	public:
		Engine();
		virtual ~Engine();

		// 게임 루프를 실행하는 함수가 될것이다
		void Run();

		// 엔진 탈주용 함수, 외부에서 호출해줄 듯
		void Quit();

		template<typename T, typename = std::enable_if_t<std::is_base_of<Level, T>::value>> void AddNewLevel()
		{
			nextLevel = std::make_shared<T>();
		}

		static Engine& Get();
		
		inline int GetWidth() const { return settings.width; }
		inline int GetHeight() const { return settings.height; }

	protected:
		// 입력 처리?
		void ProcessInput();

		// 레벨 초기화!
		void OnInitialize();

		// 엑터	초기화!
		void BeginPlay();

		// 업데이트?
		void Tick(float deltaTime);

		// 화면에 렌더링?
		void Draw();

		// 이전 입력 처리 저장?
		void SavePreviousInputStates();

		// 엔진 끝나면 정리하는 작업? 필요한가? 보통 이런 의문이 들면 필요함
		void Shutdown();

		// 설정 로드
		void LoadEngineSetting();

	protected:
		// 엔진 설정
		EngineSettings settings;

		// 종료용 플래그
		bool isQuit = false;

		// 전역 객체
		static Engine* instance;

		// 메인 레벨
		std::shared_ptr<Level> mainLevel;

		// 추가 요청된 녀석
		std::shared_ptr<Level> nextLevel;

		std::unique_ptr<Renderer> renderer;
		std::unique_ptr<Input> input;
	};

}