#include "ULightComponent.h"
#include "../SubSystem/LightManager.h"


ULightComponent::ULightComponent()
{
	ZeroMemory(&Light, sizeof(Light));
	LightManager::GetInstance()->AddLight(this);
}

ULightComponent::~ULightComponent()
{
	LightManager::GetInstance()->RemoveLight(LightID);
}

void ULightComponent::SetAmbientColor(float r, float g, float b, float a)
{
	Light.Ambient.r = r;
	Light.Ambient.g = g;
	Light.Ambient.b = b;
	Light.Ambient.a = a;
	
}

void ULightComponent::SetAmbientColor(D3DCOLORVALUE color)
{
	Light.Ambient = color;
}

D3DCOLORVALUE ULightComponent::GetAmbientColor() const
{
	return Light.Ambient;
}

void ULightComponent::SetDiffuseColor(float r, float g, float b, float a)
{
	Light.Diffuse.r = r;
	Light.Diffuse.g = g;
	Light.Diffuse.b = b;
	Light.Diffuse.a = a;
}

void ULightComponent::SetDiffuseColor(D3DCOLORVALUE color)
{
	Light.Diffuse = color;
}

D3DCOLORVALUE ULightComponent::GetDiffuseColor() const
{
	return Light.Diffuse;
}

void ULightComponent::SetSpecularColor(float r, float g, float b, float a)
{
	Light.Specular.r = r;
	Light.Specular.g = g;
	Light.Specular.b = b;
	Light.Specular.a = a;
}

void ULightComponent::SetSpecularColor(D3DCOLORVALUE color)
{
	Light.Specular = color;
}

D3DCOLORVALUE ULightComponent::GetSpecularColor() const
{
	return Light.Specular;
}

