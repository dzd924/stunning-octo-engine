#pragma once
#include "../UObject.h"
class UWidget :
    public UObject
{
public:
    UWidget();
    bool MouseCollision(int mx, int my);
    virtual bool OnMouseButtonDown(MouseType _type);
    virtual bool OnMouseButtonUp(MouseType _type);
    /*virtual void Update();*/
    void SetLocation(float x,float y);
    D3DXVECTOR3 GetLocation()const;
    void SetCenter(D3DXVECTOR3 _center);
    D3DXVECTOR3 GetCenter()const;
    void SetSize(float w, float h);
    RECT GetSize()const;

    void SetZorder(float z);
    float GetZOrder()const;

    void SetRelativeLocation(float x, float y);
    D3DXVECTOR2 SetRelativeLocation()const;
protected:
    D3DXVECTOR3 location;
  
    D3DXVECTOR3 center;
    RECT size;

    float ZOrder = 0;
    void AddToViewport(float zoder);

    void SetParent(UWidget* _parent);
    UWidget* GetParent()const;

    D3DXVECTOR2 RelativeLocation;
private:
        
};

