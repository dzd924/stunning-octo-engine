#include <d3dx9.h>
class BasePrimitive
{
public:
	BasePrimitive();
	~BasePrimitive();
	void CreateVertex();
	void OnRender();
protected:


private:
	LPDIRECT3DVERTEXBUFFER9 m_pVB = NULL;
	LPDIRECT3DDEVICE9 pDevice = nullptr;
	struct CUSTOMVERTEX
	{
		float x, y, z;
		/*DWORD color;*/
		float nx, ny, nz;// 法线
		float u, v;
		/*const static DWORD FVF = D3DFVF_XYZRHW | D3DFVF_DIFFUSE;*/
		const static DWORD FVF = D3DFVF_XYZ | D3DFVF_NORMAL|D3DFVF_TEX1;
	};
	//小格子宽高
	float w = 0.1f;
	float h = 0.1f;
	float col = 20;
	float raw = 20;

	LPD3DXEFFECT effect = nullptr;
	LPDIRECT3DVERTEXDECLARATION9 vertexDecl = nullptr;
};
