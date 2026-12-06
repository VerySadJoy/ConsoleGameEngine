#include "ScreenBuffer.h"
#include <cassert>

namespace Craft {
	ScreenBuffer::ScreenBuffer(const Vector2& screenSize) : screenSize(screenSize)
	{
		screenBuffer =	CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr);
		
		assert(screenBuffer != INVALID_HANDLE_VALUE);

		SMALL_RECT rect = {};
		rect.Top = 0;
		rect.Left = 0;
		rect.Bottom = static_cast<short>(screenSize.y - 1);
		rect.Right = static_cast<short>(screenSize.x - 1);

		BOOL result = SetConsoleWindowInfo(screenBuffer, TRUE, &rect);

		assert(result == TRUE);

		COORD coordinate = {};
		coordinate.X = static_cast<short>(screenSize.x);
		coordinate.Y = static_cast<short>(screenSize.y);

		result = SetConsoleScreenBufferSize(screenBuffer, coordinate);

		assert(result == TRUE);

		// Cursor 끄기
		CONSOLE_CURSOR_INFO info;
		GetConsoleCursorInfo(screenBuffer, &info);
		info.bVisible = FALSE;
		SetConsoleCursorInfo(screenBuffer, &info);
	}

	ScreenBuffer::~ScreenBuffer()
	{
		if (screenBuffer)
		{
			CloseHandle(screenBuffer);
		}
	}

	void ScreenBuffer::Clear() const
	{
		COORD coordinate = {};
		coordinate.X = 0;
		coordinate.Y = 0;

		// 출력용 변수
		DWORD writtenCount = 0;

		BOOL result = FillConsoleOutputCharacterA(screenBuffer, ' ', screenSize.x * screenSize.y, coordinate, &writtenCount);
	
		assert(result == TRUE);
	}
	
	void ScreenBuffer::Draw(const CHAR_INFO* const charInfo) const
	{
		COORD bufferSize = {};
		bufferSize.X = static_cast<short>(screenSize.x);
		bufferSize.Y = static_cast<short>(screenSize.y);

		COORD bufferPosition = {};
		bufferPosition.X = 0;
		bufferPosition.Y = 0;

		SMALL_RECT writeRegion = {};
		writeRegion.Top = 0;
		writeRegion.Left = 0;
		writeRegion.Bottom = static_cast<short>(screenSize.y - 1);
		writeRegion.Right = static_cast<short>(screenSize.x - 1);

		BOOL result = WriteConsoleOutputA(screenBuffer, charInfo, bufferSize, bufferPosition, &writeRegion);

		assert(result == TRUE);
	}
}