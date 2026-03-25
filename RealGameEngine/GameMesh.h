#pragma once
#include<d3dx9.h>
#include<vector>
#include<string>
using namespace std;
class GameMesh
{
public:
	void Inits(string meshName);
	void OnRender();
private:
	LPD3DXMESH m_pMesh = nullptr;
	vector<D3DMATERIAL9>         MeshMaterials;
	vector<LPDIRECT3DTEXTURE9>   MeshTextures;
	DWORD NumberMaterials = 0;
};

