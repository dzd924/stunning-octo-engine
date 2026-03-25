
#include "SubSystem/UMGManager.h"

void UMGManager::AddWidget(UWidget* w)
{
	
}

void UMGManager::Onrender()
{

}

void UMGManager::SortZOrder()
{
	/*allWidgets.push_back(w);
	for (int i = 0; i < allWidgets.size(); i ++ )
	{
		for (int j = 0; j < allWidgets.size(); i++)
		{
			if (allWidgets[i]->GetZOrder() < allWidgets[j]->GetZOrder())
			{
				UWidget* temp = allWidgets[i];
				allWidgets[i] = allWidgets[j];
				allWidgets[j] = temp;
			}
		}
	}*/
}

//void UMGManager::ProcessMouseEvent(MouseType _type,int mx,int my)
//{
//	/*for (int i = allWidgets.size() - 1; i > 0; i--)
//	{
//		if (allWidgets[i]->MouseCollision(LOWORD(lParam), HIWORD(lParam)))
//		{
//			if (allWidgets[i]->OnMouseButtonDown());
//		}
//	}*/
//}

//void UMGameManager::ProcessMessage(UINT message, WPARAM wParam, LPARAM lParam)
//{
//	int mx = LOWORD(lParam);
//	int my = HIWORD(lParam);
//	switch (message)
//	{
//	case WM_MOUSEMOVE:
//
//		break;
//	case WM_LBUTTONDOWN:
//	{
//		ProcessMouseEvent(MouseType::LButtonType, mx, my);
//	}
//
//	break;
//	case WM_RBUTTONDOWN:
//	{
//		ProcessMouseEvent(MouseType::RButtonType, mx, my);
//	}
//
//	break;
//	case WM_LBUTTONUP:
//
//		break;
//	case WM_RBUTTONUP:
//
//		break;
//	case WM_RBUTTONUP:
//		break;
//	}
//}
