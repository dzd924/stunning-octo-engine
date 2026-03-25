// RealGameEngine.cpp : 定义应用程序的入口点。
//

#include "framework.h"
#include "GameEngine.h"
//#include "RealGameEngine.h"
//#include <iostream>
//#include <d3dx9.h>
//using namespace std;
//LPDIRECT3D9 g_pD3D = NULL;
//LPDIRECT3DDEVICE9 g_pd3dDevice = NULL;
//
//// 此代码模块中包含的函数的前向声明:
//ATOM                MyRegisterClass(HINSTANCE hInstance);
//BOOL                InitInstance(HINSTANCE, int);
//LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
//
////d3d的渲染函数
//void Render()
//{
//    //清屏 渲染到后台 交换链
//    g_pd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);
//    if (SUCCEEDED(g_pd3dDevice->BeginScene()))
//    {
//       //要绘制的东西放到这写
//
//
//        g_pd3dDevice->EndScene();
//    }
//    g_pd3dDevice->Present(NULL, NULL, NULL, NULL);
//
//}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    GameEngine ge;
    ge.RunEngine();
    return 0;
    
    //MyRegisterClass(hInstance);

    //// 执行应用程序初始化:
    //if (!InitInstance (hInstance, nCmdShow))
    //{
    //    return FALSE;
    //}


    //// Enter the message loop
    //MSG msg;
    //ZeroMemory(&msg, sizeof(msg));
    //while (msg.message != WM_QUIT)
    //{
    //    if (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
    //    {
    //        TranslateMessage(&msg);
    //        DispatchMessage(&msg);
    //    }
    //    else
    //    {
    //        Render();
    //    }
    //}
    //return (int) msg.wParam;
}



//
//  函数: MyRegisterClass()
//
//  目标: 注册窗口类。
//
//ATOM MyRegisterClass(HINSTANCE hInstance)
//{
//    WNDCLASSEXW wcex;
//
//    wcex.cbSize = sizeof(WNDCLASSEX);
//
//    wcex.style          = CS_HREDRAW | CS_VREDRAW;
//    wcex.lpfnWndProc    = WndProc;
//    wcex.cbClsExtra     = 0;
//    wcex.cbWndExtra     = 0;
//    wcex.hInstance      = hInstance;
//    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_REALGAMEENGINE));
//    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
//    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
//    wcex.lpszMenuName = nullptr;//MAKEINTRESOURCEW(IDC_REALGAMEENGINE);
//    wcex.lpszClassName  = L"MyD3DTest";
//    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));
//
//    return RegisterClassExW(&wcex);
//}
//
////
////   函数: InitInstance(HINSTANCE, int)
////
////   目标: 保存实例句柄并创建主窗口
////
////   注释:
////
////        在此函数中，我们在全局变量中保存实例句柄并
////        创建和显示主程序窗口。
////
//BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
//{
//  
//
//   int w = GetPrivateProfileInt(L"CONFIG", L"width",0,L".\\gameConfig.ini");
//   int h = GetPrivateProfileInt(L"CONFIG", L"heigth",0,L".\\gameConfig.ini");
//
//   HWND desk = GetDesktopWindow();
//   RECT rc;
//   GetWindowRect(desk, &rc);
//
//   HWND hWnd = CreateWindowW(L"MyD3DTest", L"helloworld", WS_OVERLAPPEDWINDOW,
//      rc.right/2-w/2,rc.bottom/2-h/2, w,h, nullptr, nullptr, hInstance, nullptr);
//
//   if (!hWnd)
//   {
//      return FALSE;
//   }
//
//   ShowWindow(hWnd, nCmdShow);
//   UpdateWindow(hWnd);
//
//   g_pD3D = Direct3DCreate9(D3D_SDK_VERSION);
//
//   D3DPRESENT_PARAMETERS d3dpp;
//   ZeroMemory(&d3dpp, sizeof(d3dpp));
//   d3dpp.Windowed = TRUE;
//   d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
//   d3dpp.BackBufferFormat = D3DFMT_A8R8G8B8;
//
//   g_pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd,
//       D3DCREATE_SOFTWARE_VERTEXPROCESSING,
//       &d3dpp, &g_pd3dDevice);
//
//   return TRUE;
//}
//
////
////  函数: WndProc(HWND, UINT, WPARAM, LPARAM)
////
////  目标: 处理主窗口的消息。
////
////  WM_COMMAND  - 处理应用程序菜单
////  WM_PAINT    - 绘制主窗口
////  WM_DESTROY  - 发送退出消息并返回
////
////
//LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
//{
//    switch (message)
//    {
//   /* case WM_LBUTTONDOWN:
//    {
//        HWND h = FindWindow(nullptr,L"新建文本文档 - 记事本");
//        int a = 65;
//        SendMessage(h, WM_DESTROY, a, a);
//
//    }
//    break;*/
//
//   /* case WM_MOUSEMOVE:
//    {
//        int x = LOWORD(lParam);
//        int y = HIWORD(lParam);
//        char str[128] = {};
//        sprintf(str, "x=%d y=%d\n", x, y);
//        OutputDebugStringA(str);
//
//    }
//    break;*/
//   /* case WM_LBUTTONUP:
//    {
//        int x = LOWORD(lParam);
//        int y = HIWORD(lParam);
//        char str[128] = {};
//        sprintf(str, "x=%d y=%d", x, y);
//        MessageBoxA(nullptr, "警告", str, MB_OK);
//    }
//        break;*/
//    /*case WM_CHAR:
//        switch (wParam)
//        {
//        case'k':
//        case'K':
//            MessageBox(nullptr, L"警告", L"按下k按键", MB_OK);
//            break;
//        }
//        break;*/
//   
//    case WM_DESTROY:
//        /*MessageBox(nullptr, L"警告", L"程序退出", MB_OK);*/
//        PostQuitMessage(0);
//        break;
//    default:
//        return DefWindowProc(hWnd, message, wParam, lParam);
//    }
//    return 0;
//}
//
//
