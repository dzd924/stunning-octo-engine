#pragma once
#include "TSingelton.h"
#include"../Utility.hpp"
class CameraManager :
    public TSingelton<CameraManager>
{
public:
    void AddCamera(class UCameraComponent* comp);
    void Update();
    void SetCameraActive(class UCameraComponent* comp,bool _isActive);
    D3DXMATRIXA16 GetViewMatrix() const;
    D3DXMATRIXA16 GetProjMatrix() const;

    D3DXVECTOR3 GetEyeDir() const;
private:
    vector<class UCameraComponent*> allCamera;
};

