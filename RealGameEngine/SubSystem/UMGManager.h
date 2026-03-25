#pragma once
#include "TSingelton.h"
#include "../Utility.hpp"
#include "../UMG/UWidget.h"
class UMGManager :
    public TSingelton<UMGManager>
{
public:
    void AddWidget(UWidget* w);
    void Onrender();
    void SortZOrder();
   /* void ProcessMouseEvent(MouseType _type);
    void ProcessMessage(UINT message, WPARAM wParam, LPARAM lParam,bool isPressed);*/

private:
    vector<UWidget*>allWidgets;
};

