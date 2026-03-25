#include "MyActor_2.h"
#include "Component/UStaticMeshComponent.h"
#include "Component/UPointLightComponent.h"
#include "SubSystem/StaticMeshCache.h"
#include "Component/UCameraComponent.h"
MyActor_2::MyActor_2()
{
    comp1 = CreateDefualtSubobject<UStaticMeshComponent>("MyComp1");
    comp1->SetMeshAsset(StaticMeshCache::GetInstance()->FIndStaticMeshAssetByID("1001"));
    comp1->SetupAttachment(this);
    comp1->SetRelativeLocation(3, 0, 0);

    comp2 = CreateDefualtSubobject<UStaticMeshComponent>("MyComp2");
    comp2->SetMeshAsset(StaticMeshCache::GetInstance()->FIndStaticMeshAssetByID("1001"));
    comp2->SetupAttachment(this);
    comp2->SetRelativeLocation(-3, 0, 0);
}
