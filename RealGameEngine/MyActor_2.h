#pragma once
#include "AActor.h"
class MyActor_2 :
    public AActor
{
public:
    MyActor_2();
    class UStaticMeshComponent* comp1 = nullptr;
   
    class UStaticMeshComponent* comp2 = nullptr;
};

