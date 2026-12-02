	#include "Input.h"
	#include <Assert.h>
	#include <Windows.h>

	namespace Craft
	{
		Input* Input::instance = nullptr;

		Input::Input()
		{
			assert(!instance);
			instance = this;
		}

		bool Input::GetKeyDown(int keyCode) const
		{
			assert(keyCode >= 0 && keyCode < KEY_COUNT);
			return keyStates[keyCode].isKeyDown && !keyStates[keyCode].wasKeyDown;
		}

		bool Input::GetKeyUp(int keyCode) const
		{
			assert(keyCode >= 0 && keyCode < KEY_COUNT);
			return !keyStates[keyCode].isKeyDown && keyStates[keyCode].wasKeyDown;
		}

		bool Input::GetKey(int keyCode) const
		{
			assert(keyCode >= 0 && keyCode < KEY_COUNT);
			return keyStates[keyCode].isKeyDown;
		}

		Input& Input::Get()
		{
			assert(instance);
			return *instance;
		}

		void Input::ProcessInput()
		{
			for (int i = 0; i < KEY_COUNT; ++i)
			{
				keyStates[i].isKeyDown = (GetAsyncKeyState(i) & VALUE) != 0; // feat. Stack Overflow
			}
		}

		void Input::SavePreviousStates()
		{
			for (auto& state : keyStates)
			{
				state.wasKeyDown = state.isKeyDown;
			}
		}
	}