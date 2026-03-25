#pragma once
#include "ULightComponent.h"
class UPointLightComponent :
    public ULightComponent
{
public:
    UPointLightComponent();

    void SetLightLocation(D3DXVECTOR3 _location);
    void SetLightLocation(float x, float y, float z);
    D3DXVECTOR3 GetLightLocation()const;

    void SetLightRange(float _range);
    float GetLightRange()const;
    void SetLightFalloff(float _falloff);
    float GetLightFalloff()const;
protected:
   
};

