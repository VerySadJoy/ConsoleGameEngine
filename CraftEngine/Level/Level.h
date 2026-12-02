#pragma once

#include "Actor\Actor.h"
#include "Core/Core.h"
#include <memory>
#include <vector>

namespace Craft
{
	// 모든 게임 레벨의 기반이 되어야 하는 클라스
	// 게임에 배치되는 Actor를 관리해야함
	// Actor에 프레임 이벤트를 전달
	// 기타 잡다한 기능을 Actor에 제공

	class CRAFT_API Level : public std::enable_shared_from_this<Level>
	{
		friend class Engine; // Engine이 Level의 private 멤버에 접근할 수 있도록 허용. 난 남용이 너무 좋아
	public:
		Level();
		virtual ~Level();

		// 레벨 호출 시 초기화
		virtual void OnInitialized();

		// 프레임 이벤트용 함수
		virtual void BeginPlay();
		virtual void Tick(float deltaTime);
		virtual void Draw();

		// Actor 생성하는걸 안만들었네 ㅠ
		template<typename T, typename ...Args, typename = std::enable_if_t<std::is_base_of<Actor, T>::value>> std::shared_ptr<T> SpawnActor(Args&&... args)
		{
			std::shared_ptr<T> newActor = std::make_shared<T>(std::forward<Args>(args)...);
			addRequestActorList.emplace_back(newActor);

			// 주인님 찾아주기
			newActor->SetOwner(shared_from_this());	
			return newActor;
		}

		// Getter
		inline bool HasInitialized() const { return hasInitialized; }

	protected:
		// 이전 프레임에 추가 or 사형 당한 Actor 처리용
		void ProcessAddAndDestroyActors();

	protected:
		// 레벨 초기화됬는지 확인용 플래그
		bool hasInitialized = false;

		// 레벨에 배치된 Actor들
		std::vector<std::shared_ptr<Actor>> actorList;
		// 다음 프레임에 추가될 Actor들
		std::vector<std::shared_ptr<Actor>> addRequestActorList;
	};
}

