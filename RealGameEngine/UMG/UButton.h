#pragma once
#include "UContentWidget.h"
struct MyButton
{
	float x, y;
	float width, height;

	string text;

	float TextOffSetX;
	float TextOffSetY;

	float iconOffSetX;
	float iconOffSetY;
};
class UButton :
    public UContentWidget
{
public:
	
	virtual void Init();
	virtual void Render();
	
	
	
protected:
    LPD3DXSPRITE spr = nullptr;
private:
    
};

