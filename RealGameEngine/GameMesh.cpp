#include "GameMesh.h"
#include"GameEngine.h"


void GameMesh::Inits(string meshName)
{
	string path = meshName.substr(0,meshName.find_last_of("/"));
	path += "/";

	LPD3DXBUFFER buffer;
	LPD3DXBUFFER adj;

	D3DXLoadMeshFromXA(meshName.c_str(), D3DXMESH_SYSTEMMEM,
		GameEngine::GetDevice(),
		&adj,
		&buffer, NULL, &NumberMaterials,
		&m_pMesh);
	LPD3DXMESH tempMesh = nullptr;
	m_pMesh->CloneMeshFVF(D3DXMESH_SYSTEMMEM, m_pMesh->GetFVF() | D3DFVF_NORMAL, 
		GameEngine::GetDevice(), &tempMesh);
	D3DXComputeNormals(tempMesh, (DWORD*)adj->GetBufferPointer());
	D3DXMATERIAL* d3dxMaterials = (D3DXMATERIAL*)buffer->GetBufferPointer();

	for (DWORD i = 0; i < NumberMaterials; i++)
	{
		MeshMaterials.push_back(d3dxMaterials[i].MatD3D);

		LPDIRECT3DTEXTURE9 texture = nullptr;
		path+= d3dxMaterials[i].pTextureFilename;
		D3DXCreateTextureFromFileA(GameEngine::GetDevice(),path.c_str(),&texture);
		MeshTextures.push_back(texture);
	}
	adj->Release();
	buffer->Release();
	m_pMesh->Release();
	m_pMesh = tempMesh;
}

void GameMesh::OnRender()
{
	for (int i=0;i< NumberMaterials;i++)
	{
		GameEngine::GetDevice()->SetMaterial(&MeshMaterials[i]);
		GameEngine::GetDevice()->SetTexture(0,MeshTextures[i]);
		m_pMesh->DrawSubset(i);
	}
}
