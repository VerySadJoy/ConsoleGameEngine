#pragma once

#include "Core/Core.h"

namespace Craft
{
	// 2차원 벡터
	class CRAFT_API Vector2
	{
	public: // 편의 목적으로 외부 유출 작전 게터 같은거 만들기 귀찮
		int x = 0;
		int y = 0;

		// 쌀먹용
		static Vector2 Zero;
		static Vector2 One;
		static Vector2 Right;
		static Vector2 Up;

	public:
		Vector2(int x = 0, int y = 0);
		~Vector2();

		// 연산자 오버로딩
		Vector2 operator+(const Vector2& other) const;
		Vector2 operator-(const Vector2& other) const;
		Vector2 operator*(const Vector2& other) const;
		Vector2 operator*(float value) const;
		Vector2 operator/(const Vector2& other) const;

		// 대입 연산자 오버로딩
		Vector2& operator=(const Vector2& other);

		// 비교 연산자 오버로딩
		bool operator==(const Vector2& other) const;
		bool operator!=(const Vector2& other) const;
	};
}
