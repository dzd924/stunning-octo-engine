#pragma once
#include "SubSystem/TSingelton.h"
#include "Utility.hpp"
class WorldContext:public TSingelton<WorldContext>
{
public:
	void AddNode(class AActor* _actor);
	void OpenLevel(string LevelName);
	void SaveLevel(string LevelName);

	virtual void BeginPlay();
	virtual void Tick(float dt);
	virtual void Render();
private:
	vector<class AActor*> AllActors;
	
};

