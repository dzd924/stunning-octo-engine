#include "BasePriMitive.h"
#include "GameEngine.h"
#include"SubSystem/TextureCache.h"
#include"SubSystem/CameraManager.h"
BasePrimitive::BasePrimitive()
{
    pDevice = GameEngine::GetDevice();
}
BasePrimitive::~BasePrimitive()
{

}
void BasePrimitive::CreateVertex()
{
    
    //在显存中创建3个CustomVertex大小的显存空间
    //m_pVB该指针保存显存的首地址
    pDevice = GameEngine::GetDevice();

    pDevice->CreateVertexBuffer(4 * col * raw * sizeof(CUSTOMVERTEX),
        0, CUSTOMVERTEX::FVF,
        D3DPOOL_DEFAULT, &m_pVB, NULL);
    //在内存中创建3个点并赋值 local space    // x, y, z, rhw, color
    CUSTOMVERTEX vertices[1600];
    int i = 0;
    for (int y = 0; y < raw; y++)
    {
        for (int x = 0; x < col; x++)
        {
            vertices[i].x = -1.0f + w * x;
            vertices[i].y = 1 - h * y;
            vertices[i].z = 0;
            vertices[i].u = 0 + (1.0f / col) * x;
            vertices[i].v = 0 + (1.0f / raw) * y;
            vertices[i].nx = 0;
            vertices[i].ny = 0;
            vertices[i].nz = -1;

            vertices[i + 1].x = -1.0f + w * (x + 1);
            vertices[i + 1].y = 1.0f - h * y;
            vertices[i + 1].z = 0;
            vertices[i + 1].u = 0 + (1.0f / col) * (x + 1);
            vertices[i + 1].v = 0 + (1.0f / raw) * y;
            vertices[i + 1].nx = 0;
            vertices[i + 1].ny = 0;
            vertices[i + 1].nz = -1;

            vertices[i + 2].x = -1.0f + w * x;
            vertices[i + 2].y = 1.0f - h * (y + 1);
            vertices[i + 2].z = 0;
            vertices[i + 2].u = 0 + (1.0f / col) * x;
            vertices[i + 2].v = 0 + (1.0f / raw) * (y + 1);
            vertices[i + 2].nx = 0;
            vertices[i + 2].ny = 0;
            vertices[i + 2].nz = -1;

            vertices[i + 3].x = -1.0f + w * (x + 1);
            vertices[i + 3].y = 1.0f - h * (y + 1);
            vertices[i + 3].z = 0;
            vertices[i + 3].u = 0 + (1.0f / col) * (x + 1);
            vertices[i + 3].v = 0 + (1.0f / raw) * (y + 1);
            vertices[i + 3].nx = 0;
            vertices[i + 3].ny = 0;
            vertices[i + 3].nz = -1;
            i += 4;
        }
    }
    /*{
        { -1, 1, 0, 0xff00ff00, 0,0}, 
        { 1, 1, 0, 0xff00ffff, 1,0},
        { -1, -1, 0, 0xff00ff00, 0,1},
        { 1, -1, 0, 0xff00ff00, 1,1},
        
    };*/
    /*CUSTOMVERTEX vertices[361];
    vertices[0].x = 500;
    vertices[0].y = 500;
    vertices[0].rhw = vertices[0].z = 1;
    vertices[0].color = 0xff000000;
    float angle = 0;
    for (int i = 0; i < 361; i++)
    {
        vertices[i].x = 500 + 400 * cosf(angle);
        vertices[i].y = 500 + 400 * sinf(angle);
        vertices[i].rhw = vertices[i].z = 1;
        vertices[i].color = 0xffffffff;
        angle += D3DX_PI / 180;
    }*/
    //加锁显存 为显存赋值 解锁-该操作效率极低不要放置到循环中操作
    //lock加锁的第三个参数会返回显存的指针 操作该指针的内存会直接修改显存中的数据

    VOID* pVertices;
    m_pVB->Lock(0, sizeof(vertices), (void**)&pVertices, 0);
    memcpy(pVertices, vertices, sizeof(vertices));
    m_pVB->Unlock();
    
    D3DVERTEXELEMENT9 vertexElements[] =
    {
         { 0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },
         { 0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0 },
         { 0, 24, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0 },
         D3DDECL_END()
    };
    pDevice->CreateVertexDeclaration(vertexElements, &vertexDecl);
    LPD3DXBUFFER buffer = nullptr;
    D3DXCreateEffectFromFileA(pDevice, "1.fx", NULL, NULL, 0, NULL, &effect, &buffer);
    if (buffer)
    {
        OutputDebugStringA((char*)buffer->GetBufferPointer());
    }
    /*CUSTOMVERTEX* pVertices;
    m_pVB->Lock(0, 3 * sizeof(CUSTOMVERTEX), (void**)&pVertices, 0);
    pVertices[0].x = 150;
    pVertices[0].y = 50;
    pVertices[0].color = 0xff00ff00;
    pVertices[1].x = 250;
    pVertices[1].y = 250;
    pVertices[1].color = 0xff00ff00;
    pVertices[2].x = 50;
    pVertices[2].y = 250;
    pVertices[2].color = 0xff00ff00;
    pVertices[0].z = pVertices[1].z = pVertices[2].z = 0.0f;
    pVertices[0].rhw = pVertices[1].rhw = pVertices[2].rhw = 1;
    m_pVB->Unlock();*/
}

void BasePrimitive::OnRender()
{
    D3DMATERIAL9 material;//创建材质
    ZeroMemory(&material, sizeof(D3DMATERIAL9));
    material.Ambient.r = 1;
    material.Ambient.g = 1;
    material.Ambient.b = 1;
    material.Diffuse.r = 1;
    material.Diffuse.g = 1;
    material.Diffuse.b = 1;

    pDevice->SetMaterial(&material);
   
    static float time = 0.0f;
    time += 0.05f;
    float n = time;
    effect->SetFloat("n", n);

    

    D3DXMATRIXA16 world;
    D3DXMatrixIdentity(&world);

    D3DXMATRIXA16 mvp = world * CameraManager::
        GetInstance()->GetViewMatrix() * CameraManager::GetInstance()->GetProjMatrix();

    effect->SetMatrix("WorldViewProj",&mvp);

    effect->SetTexture("myTexture", TextureCache::GetInstance()->GetTextureByID("1001"));

    //将显存数据传递给GPU

    //设置灵活顶点格式FVF， 让GPU知道数据流组成功能

    //绘制基本图元 点 线 面
    //DrawPrimitive(D3DPT_TRIANGLELIST, 0, 1);
    //第一个参数绘制啥图元
    //第二个参数绘制第几个点开始绘制
    //第三个参数绘制几个图元
    //D3DPT_POINTLIST绘制点
    //D3DPT_LINELIST绘制线 2个点绘制一个线  
    //D3DPT_LINESTRIP绘制线 2个点绘制一个线，利用上次绘制线的尾点
    //D3DPT_TRIANGLELIST绘制三角形 每三个点绘制一个
    //D3DPT_TRIANGLESTRIP绘制三角形 每三个点绘制一个 新绘制的会用上次绘制三角形的最后2个点  triangle strip三角形带
    //D3DPT_TRIANGLEFAN绘制三角形 所有三角形都有共同顶点 新绘制三角形会用上一个三角形顶点

    pDevice->SetTexture(0, TextureCache::GetInstance()->GetTextureByID("1001"));
    pDevice->SetStreamSource(0, m_pVB, 0, sizeof(CUSTOMVERTEX));
    //pDevice->SetFVF(CUSTOMVERTEX::FVF);
    pDevice->SetVertexDeclaration(vertexDecl);
    effect->SetTechnique("MyEffect01");
    UINT pass = 0;
    effect->Begin(&pass, 0);
    for (int i = 0; i < pass; i ++ )
    {
        effect->BeginPass(i);
        for (int i = 0; i < col * raw; i++)
        {
            pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, i * 4, 2);
        }
        effect->EndPass();
    }
    effect->End();
}
