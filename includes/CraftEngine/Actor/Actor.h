#pragma once

#include "Core/Core.h"
#include <memory>

namespace Craft
{
	class Level;

	class CRAFT_API Actor
	{
	public:
		Actor();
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

	protected:
		// BeginPlay가 한 번만 실행됬는지 체크용
		bool hasBegunPlay = false;

		// Actor 활성화 여부
		bool isActive = true;

		// Actor 삭제 예약? 용 플래그
		bool hasExpired = false;

		// Actor의 주인님, 순환 참조를 피하기 위해 weak_ptr로 설정
		std::weak_ptr<Level> owner;
	};
}
