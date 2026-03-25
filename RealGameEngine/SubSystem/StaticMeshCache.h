#pragma once
#include "TSingelton.h"
#include "../xml/tinyxml.h"
#include "../Utility.hpp"
class StaticMeshCache :
    public TSingelton<StaticMeshCache>
{
public:
    void Init();
    FStaticMeshAsset FIndStaticMeshAssetByID(string id);
private:
    map<string, FStaticMeshAsset>allStaticMesh;

};

