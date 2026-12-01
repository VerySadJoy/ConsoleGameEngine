#include "Level.h"

namespace Craft {
	Level::Level()
	{
	}

	Level::~Level()
	{
	}

	void Level::OnInitialized()
	{
		hasInitialized = true;
	}

	void Level::BeginPlay()
	{
		// Actor 초기화 시 한번만 걍 호출.
		for (auto& actor : actorList)
		{
			if (actor->HasBegunPlay()) // 이중호출 방지
			{
				continue;
			}
			actor->BeginPlay();
		}
	}

	void Level::Tick(float deltaTime)
	{
		for (auto& actor : actorList)
		{
			if (!actor->IsActive()) // 비활성화된 Actor는 업데이트 안함
			{
				continue;
			}
			actor->Tick(deltaTime);
		}
	}

	void Level::Draw()
	{
		for (auto& actor : actorList)
		{
			if (!actor->IsActive()) // 비활성화된 Actor는 렌더링 안함
			{
				continue;
			}
			actor->Draw();
		}
	}

	void Level::ProcessAddAndDestroyActors()
	{
		for (auto it  = actorList.begin(); it != actorList.end();)
		{
			// 제거 요청됬는지 확인
			if ((*it)->HasExpired())
			{
				it = actorList.erase(it);
				continue;
			}

			++it;
		}

		if (addRequestActorList.empty())
		{
			return;
		}

		for (const auto& actor : addRequestActorList)
		{
			actorList.emplace_back(actor);	
		}

		// 정리
		addRequestActorList.clear();
	}
}