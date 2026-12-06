#pragma once

#include "Math/Vector2.h"
#include <Windows.h>

namespace Craft {
	class ScreenBuffer
	{
	public:
		ScreenBuffer(const Vector2& screenSize);
		~ScreenBuffer();

		void Clear() const;
		void Draw(const CHAR_INFO* const charInfo) const;

		inline HANDLE GetScreenBuffer() const { return screenBuffer; }

	private:
		// Screen Buffer Handle
		HANDLE screenBuffer = nullptr;
		
		// Screen Size
		Vector2 screenSize;
	};
}