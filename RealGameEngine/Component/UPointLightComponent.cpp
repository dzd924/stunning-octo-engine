#include "UPointLightComponent.h"

UPointLightComponent::UPointLightComponent()
{
	Light.Type = D3DLIGHTTYPE::D3DLIGHT_POINT;
}

void UPointLightComponent::SetLightLocation(D3DXVECTOR3 _location)
{
	Light.Position = _location;
}

void UPointLightComponent::SetLightLocation(float x, float y, float z)
{
	Light.Position.x = x;
	Light.Position.y = y;
	Light.Position.z = z;
}

D3DXVECTOR3 UPointLightComponent::GetLightLocation() const
{
	return Light.Position;
}

void UPointLightComponent::SetLightRange(float _range)
{
	Light.Range = _range;
}

float UPointLightComponent::GetLightRange() const
{
	return Light.Range;
}

void UPointLightComponent::SetLightFalloff(float _falloff)
{
	Light.Falloff = _falloff;
}

float UPointLightComponent::GetLightFalloff() const
{
	return Light.Falloff;
}
