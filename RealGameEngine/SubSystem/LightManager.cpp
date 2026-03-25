
#include "LightManager.h"
#include "../GameEngine.h"

void LightManager::AddLight(ULightComponent* LightRef)
{
	LightRef->LightID = allLights.size();
	GameEngine::GetDevice()->SetLight(LightRef->LightID, &LightRef->Light);
	GameEngine::GetDevice()->LightEnable(LightRef->LightID, true);
	allLights.push_back(LightRef);
}

void LightManager::RemoveLight(int LightID)
{
	for (int i = 0; i < allLights.size(); i++)
	{
		GameEngine::GetDevice()->SetLight(allLights[i]->LightID, nullptr);
		GameEngine::GetDevice()->LightEnable(allLights[i]->LightID, false);
	}
	for (int i = 0; i < allLights.size(); i++)
	{
		if (allLights[i]->LightID == LightID)
		{
			auto p = allLights.begin() + 1;
			allLights.erase(p);
		}
	}
	for (int i = 0; i < allLights.size(); i++)
	{
		allLights[i]->LightID = i;
		GameEngine::GetDevice()->SetLight(allLights[i]->LightID, &allLights[i]->Light);
		GameEngine::GetDevice()->LightEnable(allLights[i]->LightID, true);
	}
}

void LightManager::Update()
{
	for (int i = 0; i < allLights.size(); i++)
	{
		GameEngine::GetDevice()->SetLight(allLights[i]->LightID, &allLights[i]->Light);
		GameEngine::GetDevice()->LightEnable(allLights[i]->LightID, true);
	}
}
