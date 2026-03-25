#include "USpotLightComponent.h"

USpotLightComponent::USpotLightComponent()
{
	Light.Type = D3DLIGHTTYPE::D3DLIGHT_SPOT;
}

void USpotLightComponent::SetDirectional(D3DXVECTOR3 dir)
{
	D3DXVec3Normalize(&dir, &dir);
	Light.Direction = dir;
}

void USpotLightComponent::SetDirectional(float x, float y, float z)
{
	D3DXVECTOR3 dir(x, y, z);
	D3DXVec3Normalize(&dir, &dir);
	Light.Direction = dir;
}

D3DXVECTOR3 USpotLightComponent::GetDirectional() const
{
	return Light.Direction;
}

void USpotLightComponent::SetInnerAngle(float angle)
{
	Light.Theta = angle * (D3DX_PI / 180.0f);
}

float USpotLightComponent::GetInnerAngle() const
{
	return Light.Theta /(D3DX_PI / 180.0f);
}

void USpotLightComponent::SetOuterAngle(float angle)
{
	Light.Phi = angle * (D3DX_PI / 180.0f);
}

float USpotLightComponent::GetOuterAngle() const
{
	return Light.Phi / (D3DX_PI / 180.0f);
}

void USpotLightComponent::SetConstantAttenuation(float Attenuation)
{
	Light.Attenuation0 = Attenuation;
}

float USpotLightComponent::GetConstantAttenuation() const
{
	return Light.Attenuation0;
}

void USpotLightComponent::SetLinearAttenuation(float Attenuation)
{
	Light.Attenuation1 = Attenuation;
}

float USpotLightComponent::GetLinearAttenuation() const
{
	return Light.Attenuation1;
}

void USpotLightComponent::SetQuadraticAttenuation(float Attenuation)
{
	Light.Attenuation2 = Attenuation;
}

float USpotLightComponent::GetQuadraticAttenuation() const
{
	return Light.Attenuation2;
}

