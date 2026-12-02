#pragma once

#include "Core\Core.h"

namespace Craft
{
	class CRAFT_API Input
	{
		// Engine에서 특정 함수 접근 허용
		friend class Engine;

		// 키 입력 상태 체크용
		struct KeyState
		{
			bool isKeyDown = false; // 현재 눌려있는지 체크용
			bool wasKeyDown = false; // 이전 프레임에 눌려있었는지 체크용
		};

	public:
		Input();
		~Input() = default;

		// 이전 프레임에 키 안 눌렸다가 현재 프레임에 눌림
		bool GetKeyDown(int keyCode) const;

		// 이전 프레임에 키 눌렸다가 현재 프레임에 안 눌림
		bool GetKeyUp(int keyCode) const;

		// 현재 프레임에 눌려있으면 계속 호출
		bool GetKey(int keyCode) const;

		// 싱글톤 조아
		static Input& Get();

	private:
		// 현재 프레임에 키가 눌렸는지 확인
		void ProcessInput();

		// 현재 프레임 처리 후 이전 프레임으로 상태 저장
		void SavePreviousStates();

	private:
		// 대충 키 수
		const int KEY_COUNT = 256;
		const int VALUE = 0x8000;

		// 키 입력 상태 저장용
		KeyState keyStates[256] = {};

		// 싱글톤을 남발합시다
		static Input* instance;
	};
}
