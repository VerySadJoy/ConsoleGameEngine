#pragma once

#include "Core/Core.h"
#include "Math/Vector2.h"
#include "Math/Color.h"
#include <memory>
#include <string>

namespace Craft
{
	class Level;

	class CRAFT_API Actor
	{
	public:
		Actor(const std::string& image = "", const Vector2& position = Vector2::Zero, Color color = Color::White);
		virtual ~Actor();

		// 프레임 이벤트용 함수
		virtual void BeginPlay();
		virtual void Tick(float deltaTime);
		virtual void Draw();

		// Actor를 파괴하라
		void Destroy();

		// 엔진 종료 요청
		void QuitGame();

		// Getter
		inline bool HasBegunPlay() const { return hasBegunPlay; }
		inline bool IsActive() const { return isActive && !hasExpired; }
		inline bool HasExpired() const { return hasExpired; }

		std::shared_ptr<Level> GetOwner();
		void SetOwner(std::weak_ptr<Level> newOwner);
		
		// 위치를 protected로 한 자의 최후
		inline Vector2 GetPosition() const { return position; }
		void SetPosition(const Vector2& position);

	protected:
		// BeginPlay가 한 번만 실행됬는지 체크용
		bool hasBegunPlay = false;

		// Actor 활성화 여부
		bool isActive = true;

		// Actor 삭제 예약? 용 플래그
		bool hasExpired = false;

		// Actor의 주인님, 순환 참조를 피하기 위해 weak_ptr로 설정
		std::weak_ptr<Level> owner;

		// 그리기용
		std::string image;
		Color color = Color::White;
		int width = 0; // 높이는 걍 1로 제한합시다 시스템이 복잡해져
		int sortingOrder = 0;
		Vector2 position;
	};
}
