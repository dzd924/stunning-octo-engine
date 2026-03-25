#include "UDirectionalLightComponent.h"

UDirectionalLightComponent::UDirectionalLightComponent()
{
	Light.Type = D3DLIGHTTYPE::D3DLIGHT_DIRECTIONAL;;
}

void UDirectionalLightComponent::SetDirectional(D3DXVECTOR3 dir)
{
	D3DXVec3Normalize(&dir, &dir);
	Light.Direction = dir;
}

void UDirectionalLightComponent::SetDirectional(float x, float y, float z)
{
	D3DXVECTOR3 dir(x, y, z);
	D3DXVec3Normalize(&dir, &dir);
	Light.Direction = dir;
}

D3DXVECTOR3 UDirectionalLightComponent::GetDirectional() const
{
	return Light.Direction;
}
