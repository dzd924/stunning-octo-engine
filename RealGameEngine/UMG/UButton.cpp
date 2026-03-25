#include "UButton.h"
#include "../GameEngine.h"
#include "../SubSystem/TextureCache.h"
void UButton::Init()
{
	D3DXCreateSprite(GameEngine::GetDevice(), &spr);
}

void UButton::Render()
{
	//spr->Begin(D3DXSPRITE_ALPHABLEND);
	////RECT rc = { 0,0,70,124 };
	//D3DXMATRIXA16 mat;
	//D3DXMatrixTranslation(&mat, location.x, location.y, location.z);

	//spr->SetTransform(&mat);
	//spr->Draw(TextureCache::GetInstance()->GetTextureByID("1004"),&size,&center,&location,0xFFFFFFFF);
	//spr->End();
	//float iconAbsX = btn.x + btn.iconOffsetX;
	//float iconAbsY = btn.y + btn.iconOffsetY;

	//float textAbsX = btn.x + btn.textOffsetX;
	//float textAbsY = btn.y + btn.textOffsetY;
	//if (uniqueChild)
	//{
	//	uniqueChild->Render();
	//}
	//
}
