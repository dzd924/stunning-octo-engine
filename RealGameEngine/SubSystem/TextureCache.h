#pragma once
#include <d3dx9.h>
#include "string"
#include "TSingelton.h"
#include "../xml/tinyxml.h"
using namespace std;
struct FTextureObject
{
	string id = "";
	string name = "";
	LPDIRECT3DTEXTURE9 texture = nullptr;
	UINT w = 0;
	UINT h = 0;
	string path = "";
};
class TextureCache :public TSingelton<TextureCache>
{
public:
	void Init();
	//根据ID name 路径引用获取当前纹理
	LPDIRECT3DTEXTURE9 GetTextureByID(string id);
	

private:
	map<string, FTextureObject>allTextures;
};

