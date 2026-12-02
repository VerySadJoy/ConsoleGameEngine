#pragma once

#pragma warning(disable: 4251) // 건방지게 경고하지마라

#define DLLEXPORT __declspec(dllexport)
#define DLLIMPORT __declspec(dllimport)

#if defined(ENGINE_BUILD_DLL)
#define CRAFT_API DLLEXPORT
#else
#define CRAFT_API DLLIMPORT
#endif