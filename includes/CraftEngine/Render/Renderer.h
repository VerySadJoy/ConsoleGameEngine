#pragma once

#include "Core/Core.h"
#include "Math/Vector2.h"
#include "Math/Color.h"
#include <vector>
#include <string>
#include <memory>

namespace Craft
{

	class ScreenBuffer;

	class CRAFT_API Renderer
	{
		// 대충 이것저것 합치는 구조체
		struct RenderCommand
		{
			std::string image; // 넌 이제부터 이미지여

			Vector2 position;

			Color color = Color::White;

			int sortingOrder = -1;
		};

		struct Frame
		{
			Frame(int bufferCount);
			~Frame();

			void Clear(const Vector2& screenSize);

			// 문자용 배열 ㅇㅁㅇ
			std::unique_ptr<CHAR_INFO[]> charInfoArray;

			// 그리기 정렬용 배열 ㅇㅁㅇ
			std::unique_ptr<int[]> sortingOrderArray;
		};

	public:
		Renderer(const Vector2 screenSize);
		~Renderer();

		void Submit(const std::string& image, const Vector2& position, const Color color = Color::White, const int sortingOrder = 0);

		// Engine 호출용 이벤트
		void Draw();

		static Renderer& Get();

	private:
		// 진짜 그리기용
		void DrawRenderQueue();

		// 프레임 시작 시 화면 지우는 용
		void Clear();

		// 먼 미래의 내가 이중 버퍼를 구현할 거 같으니 버퍼 교환용
		void Present();

		const ScreenBuffer* const GetCurrentBuffer() const;

	private:
		static Renderer* instance; // 싱글톤의 시대가 올까요?
		// 이번 프레임에 화면에 그릴 녀석들, 동적 배열이긴하지만 내가 큐처럼 쓰면 상관 없음
		std::vector<RenderCommand> renderQueue;

		Vector2 screenSize;

		// 이중 버퍼링용
		std::unique_ptr<Frame> frame;
		std::unique_ptr<ScreenBuffer> screenBufferArray[2] = {};
		int backBufferIndex = 0;
	};
}
