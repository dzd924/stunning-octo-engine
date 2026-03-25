#pragma once
#include "UWidget.h"
class UFrameAniate :
    public UWidget
{
public:
    void CreateFrameAnimate(string _id,float w,float h,int _nFrames,float _fps);

    virtual void Init();
    virtual void Render();
    virtual void Tick(float dt);
protected:

    string TextureID = "";
    float CellWidget = 0;
    float CellHeight = 0;
    int nFrames = 0;
    float fps = 0;

    LPD3DXSPRITE spr = nullptr;
   
    int curFrame = 0;

    float ct = 0;
private:

};

