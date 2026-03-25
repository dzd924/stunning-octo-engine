#include "GameEngine.h"
#include "BasePriMitive.h"
#include "SubSystem/TextureCache.h"
#include "GameMesh.h"
#include "SubSystem/StaticMeshCache.h"
#include "AActor.h"
#include "Component/USceneComponent.h"
#include "Component/USpotLightComponent.h"
#include "Component/UPointLightComponent.h"
#include "SubSystem/LightManager.h"
#include "SubSystem/CameraManager.h"
#include "MyActor_1.h"
#include "MyActor_2.h"
#include"WorldContext.h"
#include"Component/UStaticMeshComponent.h"
#include "UMG/UButton.h"
#include"UMG/UWidget.h"
#include"UMG/UFrameAniate.h"
#include"UMG/TestButton1.h"
#include"UMG/UButton2.h"
#include"d3dx9.h"
#include"SubSystem/UMGManager.h"


//#include "../UMG/UTextBlock.h"

MyActor_2* m = nullptr;
AActor* p = nullptr;
BasePrimitive* bp;
UFrameAniate* t = nullptr;
TestButton1* B1 = nullptr;
UButton2* B2 = nullptr;

//UTextBlock* T1 = nullptr;

//D3DXVECTOR2 vec[2];
//bool isBegin = false;
//vector<MyLine> allLines;
//D3DCOLOR LineColor = 0xffffffff;

LPDIRECT3DDEVICE9 GameEngine::m_pd3dDevice = nullptr;
GameMesh Mesh;
float GameEngine::deltaTime = 0;
float playTime;
GameTime GameEngine::gameTime;
float GameEngine::playTime = 0;


LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    /*UMGManager::GetInstance()->ProcessMessage(message, wParam, lParam);*/
    switch (message)
    { 
    case WM_CHAR:
    {
        switch (wParam)
        {
        case's':
        case'S':
            WorldContext::GetInstance()->SaveLevel("other.xml");
            break;
        }
    }
    break;
    /*case WM_CHAR:
    {
        switch (wParam)
        {
        case 'r':
        case 'R':
            LineColor = 0xffff0000;
            break;
        case 'g':
        case 'G':
            LineColor = 0xff00ff00;
            break;
        case 'b':
        case 'D':
            LineColor = 0xff00ffff;
            break;
        }
        break;
    }    
    case WM_LBUTTONDOWN:
        vec[0].x = LOWORD(lParam);
        vec[0].y = HIWORD(lParam);
        vec[1].x = LOWORD(lParam);
        vec[1].y = HIWORD(lParam);
        isBegin = true;
        break;
    case WM_LBUTTONUP:
    {
        vec[1].x = LOWORD(lParam);
        vec[1].y = HIWORD(lParam);
        isBegin = false;
        MyLine m;
        m.line[0] = vec[0];
        m.line[1] = vec[1];
        m.Color = LineColor;
        allLines.push_back(m);
    }
        break;
    case WM_MOUSEMOVE:
        if (isBegin)
        {
            vec[1].x = LOWORD(lParam);
            vec[1].y = HIWORD(lParam);
        }
        break;*/
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
void GameEngine::RegisterWindows()
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = GetModuleHandle(NULL);
    wcex.hIcon = LoadIcon(GetModuleHandle(NULL), MAKEINTRESOURCE(IDI_REALGAMEENGINE));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = nullptr;//MAKEINTRESOURCEW(IDC_REALGAMEENGINE);
    wcex.lpszClassName = L"MyD3DTest";
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    RegisterClassExW(&wcex);
}

void GameEngine::CreateWindows()
{
    int w = GetPrivateProfileInt(L"CONFIG", L"width", 0, L".\\gameConfig.ini");
    int h = GetPrivateProfileInt(L"CONFIG", L"heigth", 0, L".\\gameConfig.ini");

    HWND desk = GetDesktopWindow();
    RECT rc;
    GetWindowRect(desk, &rc);

    hWnd = CreateWindowW(L"MyD3DTest", L"helloworld", WS_OVERLAPPEDWINDOW,
        rc.right / 2 - w / 2, rc.bottom / 2 - h / 2, w, h, nullptr, nullptr, GetModuleHandle(NULL), nullptr);


    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);
}

void GameEngine::CreateDevice()
{
    m_pD3D = Direct3DCreate9(D3D_SDK_VERSION);

    D3DPRESENT_PARAMETERS d3dpp;
    ZeroMemory(&d3dpp, sizeof(d3dpp));
    d3dpp.Windowed = TRUE;
    d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    d3dpp.BackBufferFormat = D3DFMT_A8R8G8B8;
    d3dpp.EnableAutoDepthStencil = true;
    d3dpp.AutoDepthStencilFormat = D3DFMT_D24S8;

    m_pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd,
        D3DCREATE_SOFTWARE_VERTEXPROCESSING,
        &d3dpp, &m_pd3dDevice);

    /*D3DXCreateLine(m_pd3dDevice, &line);*/
    //bp.CreateVertex();
    //渲染状态的切换效率低下
    m_pd3dDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    //无法线的模型如何看到 关闭光照
    m_pd3dDevice->SetRenderState(D3DRS_LIGHTING,true);
    m_pd3dDevice->SetRenderState(D3DRS_AMBIENT, 0x00202020);

    //默认渲染是实体渲染
    //m_pd3dDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);//wireframe线框图
    m_pd3dDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);//solid实体模式

    //开启深度测试
    m_pd3dDevice->SetRenderState(D3DRS_ZENABLE, true);

    TextureCache::GetInstance()->Init();
    Mesh.Inits("Resource/Mesh/tiger/tiger.x");
    StaticMeshCache::GetInstance()->Init();

    WorldContext::GetInstance()->OpenLevel("World.xml");

   /* m = new MyActor_2;*/

   /* t = new UFrameAniate;
    t->Init();
    t->CreateFrameAnimate("1004", 70, 124, 4,8);*/

    /*B1 = new TestButton1;
    B2 = new UButton2;
    B1->Init();
    B2->Init();
    B1->SetSize(256,256);
    B2->SetSize(256,256);
    B2->SetLocation(0,0);
    B2->SetLocation({ 100, 100, 0 });

    T1->AddToViewport(1);
    T1 = new UTextBlock;
    tb->Init(80, 200);
    tb->setrelativelocation(80, 100);
    T1->Init();*/
   
    bp = new BasePrimitive;
    bp->CreateVertex();


    /*AActor* ap = new AActor;*/

    p = new AActor;

    //USceneComponent* comp = new USceneComponent;
    //USceneComponent* comp = CreateDefualtSubobject<USceneComponent>("MyComp");

    /*UStaticMeshComponent* comp = CreateDefualtSubobject<UStaticMeshComponent>("MyComp");
    comp->SetMeshAsset(StaticMeshCache::GetInstance()->FIndStaticMeshAssetByID("1001"));
    comp->SetupAttachment(p);
    p->SetActorLocation(0, 0, 0);
    comp->SetRelativeLocation(0, 0, 0);*/

    /*ap->SetActorScaling(2, 2, 2);
    comp->SetRelativeScaling(1, 1.5f, 1);*/


   /* auto world = comp->GetWorldScaling();*/


    /*UPointLightComponent* light = CreateDefualtSubobject<UPointLightComponent>("MyLight");
    light->SetupAttachment(p);
    light->SetLightLocation(0, 0, -2);
    light->SetAmbientColor(0.3f, 0.3f, 0.3f);
    light->SetDiffuseColor(0.7f, 0.7f, 0.7f);
    light->SetLightRange(100);
    light->SetLightFalloff(1.2f);*/

    

   
}
float x = 0;
float y = 0;
float r = 1;

void GameEngine::OnUpdate(float dt)
{
    LightManager::GetInstance()->Update();

    LightManager::GetInstance()->Update();
    CameraManager::GetInstance()->Update();
    WorldContext::GetInstance()->Tick(dt);

    
 
    //经典光照
    //光的属性与对应的光照材质
    //光源 平行光 点光源 聚光灯
    //平行光 无位置 有照射方向
    //任何图形库中涉及方向都需要单位化
    //点光源 火把
    //聚光灯 手电筒
    //D3DLIGHT9 light;//创建一个 光源结构体 并清零
    //ZeroMemory(&light, sizeof(light));
    //light.Type = D3DLIGHTTYPE::D3DLIGHT_POINT;//光源类型
    //light.Ambient.r = light.Ambient.g = light.Ambient.b = 0.3f;//环境光
    //light.Diffuse.r = 1.0f;
    //light.Diffuse.g = 1.0f;
    //light.Diffuse.b = 1.0f;//漫反射光

    //D3DXVECTOR3 dir(0, 0, 1);//光照方向
    //D3DXVec3Normalize(&dir, &dir);//单位化
    //light.Direction = dir;//赋值
    
    //light.Position = D3DXVECTOR3(0, 0, -3.f);//光源在世界坐标中的位置   Z 轴稍微靠近摄像机
    //light.Range = 100;//光源最大影响距离
    //light.Falloff=0.3f;//参数只对 聚光灯（SpotLight）有效  控制聚光灯中心到边缘的亮度衰减

    //light.Attenuation0=0.2f;//距离衰减公式：常数衰减 线性衰减 二次衰减 
    //light.Attenuation1=0.12f;
    //light.Attenuation2=0.03f;
    //light.Theta = D3DX_PI / 3.0f;
    //light.Phi = D3DX_PI / 6.0f;

    //m_pd3dDevice->SetLight(0, &light);//设置光源
    //m_pd3dDevice->LightEnable(0, true);//打开光源


    //世界变换 将模型或顶点转换到你的游戏世界的坐标中
    //每个世界中可视的物体都要设置属于它自己的世界变换
    //世界变换包含位置 旋转 缩放   

    //D3DXMATRIXA16 worldMat,m1,m2,m3;

    /*memset(&worldMat, 0, sizeof(D3DXMATRIXA16));
    ZeroMemory(&worldMat, sizeof(D3DXMATRIXA16));*/

    /*D3DXMatrixIdentity(&worldMat);
    static float angle1 = 0, angle2 = 0;
    angle1 += D3DX_PI / 60.0f;
    angle2 += D3DX_PI / 6;*/

    /* D3DXMatrixRotationX(&worldMat, D3DX_PI / 6.0f);*/        //位置
    /*D3DXMatrixTranslation(&worldMat, 2, 0, 0); */             //位置
    /*D3DXMatrixRotationYawPitchRoll(&worldMat, angle, 0, 0);*/ //旋转
    /*D3DXMatrixScaling(&worldMat, 1, 1, 1);*/                  //缩放

    //自传方案
   /* D3DXMatrixTranslation(&m1, 0, 0, 0);
    D3DXMatrixRotationYawPitchRoll(&m2, angle, 0, 0);
    D3DXMatrixScaling(&m3, 1, 1, 1);
    worldMat = m1 * m2 * m3;*/

    //公转方案
    /*x = 0 + r * cosf(angle1);
    y = 0 + r * sinf(angle1);
    D3DXMatrixTranslation(&m1, x, y, 0);
    D3DXMatrixRotationZ(&m2, angle2);
    worldMat = m2 * m1;*/

    //m_pd3dDevice->SetTransform(D3DTS_WORLD, &worldMat);

    //视图变换 摄像机 所有物体共享同一个
   /*D3DXVECTOR3 vEyePt(0.0f, 0, -5.0f);
    D3DXVECTOR3 vLookatPt(0.0f, 0.0f, 0.0f);
    D3DXVECTOR3 vUpVec(0.0f, 1.0f, 0.0f);
    D3DXMATRIXA16 matView;
    D3DXMatrixLookAtLH(&matView, &vEyePt, &vLookatPt, &vUpVec);
    m_pd3dDevice->SetTransform(D3DTS_VIEW, &matView);*/
    //投影变换 洗胶卷 所有东西共享一个
    //D3DXMATRIXA16 matProj;
    //fovy相机的镜头角度
    //aspect屏幕的宽高比
    //zn进裁面 距离摄像机的顶点在这个距离之内将被裁减
    //zf远裁面 距离摄像机的顶点超过这个距离被裁减
   /* D3DXMatrixPerspectiveFovLH(&matProj, D3DX_PI / 4, 1280.0f/960.0f, 1.0f, 100.0f);
    m_pd3dDevice->SetTransform(D3DTS_PROJECTION, &matProj);*/

}

void GameEngine::OnRender()
{
    m_pd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);
    if (SUCCEEDED(m_pd3dDevice->BeginScene()))
    {
        //要绘制的东西放到这写
       /* line->Begin();
   
        line->Draw(vec,2,LineColor);
        line->End();

        for (int i = 0; i < allLines.size(); i++)
        {
            line->Draw(allLines[i].line, 2, allLines[i].Color);
        }

        m_pd3dDevice->EndScene();*/

        bp->OnRender();
       /* Mesh.OnRender();*/
       p->Render();

        /*B2->Render();
        B1->Render();*/

       /* WorldContext::GetInstance()->Render();*/
        m_pd3dDevice->EndScene();
        
    }
    m_pd3dDevice->Present(NULL, NULL, NULL, NULL);
}

void GameEngine::RunEngine()
{
    RegisterWindows();
    CreateWindows();
    CreateDevice();
    MSG msg;
    ZeroMemory(&msg, sizeof(msg));
    while (msg.message != WM_QUIT)
    {
        if (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            static float nt = timeGetTime();
            OnUpdate(deltaTime);
            OnRender();
            deltaTime = (timeGetTime() - nt) / 1000.0f;
            nt = timeGetTime();
            playTime += deltaTime;

        }
    }
}
GameTime GameEngine::GetPlayTime()
{
    GameTime t;
    t.sec = GetPlaySecond() % 60;
    t.min = GetPlaySecond() / 60;
    t.hour = GetPlaySecond() % 3600;
    t.min = (GetPlaySecond() % 3600) / 60;
    t.sec = (GetPlaySecond() % 3600) % 60;
    return t;
}