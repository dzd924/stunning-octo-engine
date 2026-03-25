#pragma once
#include "UButton.h"
class UButton2 :
    public UButton
{
public:
    bool OnMouseButtonDown2();
    virtual bool OnMouseButtonUp(MouseType _type);
};

