#include "Actor.h"
#include "Engine\Engine.h"
#include "Level\Level.h"
#include "Render/Renderer.h"

namespace Craft {
	Actor::Actor(const std::string& image, const Vector2& position, Color color) : image(image), position(position), color(color), width(static_cast<int>(image.length()))
	{
	}

	Actor::~Actor()
	{
	}

	void Actor::BeginPlay()
	{
		hasBegunPlay = true;
	}

	void Actor::Tick(float deltaTime)
	{
	}

	void Actor::Draw()
	{
		if (!IsActive())
		{
			return;
		}

		// 그려주세요
		Renderer::Get().Submit(image, position, color, sortingOrder);
	}

	void Actor::Destroy()
	{
		// 다음 프레임에 얜 죽어야함
		hasExpired = true;
	}

	void Actor::QuitGame()
	{
		Engine::Get().Quit();
	}

	std::shared_ptr<Level> Actor::GetOwner()
	{
		return owner.lock();
	}

	void Actor::SetOwner(std::weak_ptr<Level> newOwner)
	{
		owner = newOwner;
	}

	void Actor::SetPosition(const Vector2& position)
	{
		if (this->position == position)
		{
			return;
		}

		this->position = position;
	}
}	