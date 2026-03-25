
#pragma once
#include "TSingelton.h"
#include "../Utility.hpp"
#include "../Component/ULightComponent.h"

class LightManager :
	public TSingelton<LightManager>
{
public:
	void AddLight(ULightComponent* LightRef);

	void RemoveLight(int LightID);

	void Update();
private:
	vector<ULightComponent*> allLights;
};