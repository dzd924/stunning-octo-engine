#include "MyActor_1.h"
#include "Component/UStaticMeshComponent.h"
#include "Component/UPointLightComponent.h"
#include "SubSystem/StaticMeshCache.h"
#include "Component/UCameraComponent.h"

MyActor_1::MyActor_1()
{
    comp = CreateDefualtSubobject<UStaticMeshComponent>("MyComp");
    comp->SetMeshAsset(StaticMeshCache::GetInstance()->FIndStaticMeshAssetByID("1001"));
    comp->SetupAttachment(this);
    comp->SetRelativeLocation(0, 0, 0);

    light = CreateDefualtSubobject<UPointLightComponent>("MyLight");
    light->SetupAttachment(this);
    light->SetLightLocation(0, 0, -2);
    light->SetAmbientColor(0.3f, 0.3f, 0.3f);
    light->SetDiffuseColor(0.7f, 0.7f, 0.7f);
    light->SetLightRange(100);
    light->SetLightFalloff(1.2f);


    camera = CreateDefualtSubobject<UCameraComponent>("MyCamera");
    camera->SetCameraPosition(D3DXVECTOR3(-15, 0, 0));

    camera->SetCameraActive(true);
}
