#pragma once

#include "Core\Core.h"
#include "Windows.h"

namespace Craft
{
	// 글자 색용
	enum class CRAFT_API Color : WORD
	{
		Red = FOREGROUND_RED,
		Green = FOREGROUND_GREEN,
		Blue = FOREGROUND_BLUE,
		Yellow = Red | Green,
		Purple = Red | Blue,
		Cyan = Green | Blue,
		White = Red | Green | Blue,
		SuperWhite = White | FOREGROUND_INTENSITY,

	};
}