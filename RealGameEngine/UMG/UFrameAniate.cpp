#include "UFrameAniate.h"
#include "../GameEngine.h"
#include "../SubSystem/TextureCache.h"

void UFrameAniate::CreateFrameAnimate(string _id, float w, float h, int _nFrames, float _fps)
{
	TextureID = _id;
	CellWidget = w;
	CellHeight = h;
	nFrames = _nFrames;
	fps = _fps;
}

void UFrameAniate::Init()
{
	D3DXCreateSprite(GameEngine::GetDevice(), &spr);//DirectX 2D绘制接口 后面用它来画贴图
}

void UFrameAniate::Render()
{
	spr->Begin(D3DXSPRITE_ALPHABLEND);
	spr->Draw(TextureCache::GetInstance()->GetTextureByID(TextureID), &size, &center, &location, 0xFFFFFFFF);
	spr->End();
}

void UFrameAniate::Tick(float dt)
{
	if (GetAsyncKeyState('S'))
	{
		SetRect(&size, 0 + curFrame * CellWidget, 0, CellWidget + curFrame * CellWidget, CellHeight);
	}
	if (GetAsyncKeyState('A'))
	{
		SetRect(&size, 0 + curFrame * CellWidget, CellHeight, CellWidget + curFrame * CellWidget, 2*CellHeight);
	}
	if (GetAsyncKeyState('D'))
	{
		SetRect(&size, 0 + curFrame * CellWidget, 2*CellHeight, CellWidget + curFrame * CellWidget, 3*CellHeight);
	}
	if (GetAsyncKeyState('W'))
	{
		SetRect(&size, 0 + curFrame * CellWidget, 3 * CellHeight, CellWidget + curFrame * CellWidget, 4*CellHeight);
	}
	
	
	ct += dt;
	if (ct > 1.0f / fps)
	{
		curFrame++;
		ct = 0;
	}
	
	if (curFrame > nFrames-1)
	{
		curFrame = 0;
	}
}
