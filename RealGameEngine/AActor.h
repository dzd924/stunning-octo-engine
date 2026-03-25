#pragma once
#include "UObject.h"
#include "vector"
using namespace std;
struct FRotator
{
    float roll = 0;
    float pitch = 0;
    float yaw = 0;
    FRotator operator-(FRotator _other)
    {
        FRotator r;
        r.pitch = pitch - _other.pitch;
        r.yaw = yaw - _other.yaw;
        r.roll = roll - _other.roll;
        return r;
    }
};
class AActor :
    public UObject
{
public:
    AActor();
    ~AActor();
    virtual void BeginPlay();
    virtual void Tick(float dt);
    virtual void Update();
    virtual void Render();
    virtual void EndPlay();
    void SetActorLocation(float x, float y, float z);
    D3DXVECTOR3 GetActorLocation()const;
    void SetActorRotation(float pitch, float yaw, float roll);
    FRotator GetActorRotation()const;
    void SetActorScaling(float sx, float sy, float sz);
    D3DXVECTOR3 GetActorScaling()const;

    void AddActorComponent(UObject*comp);
    void AddSceneComponent(UObject* comp);
protected:
    D3DXMATRIXA16 transform;
    D3DXMATRIXA16 location;
    D3DXMATRIXA16 rotation;
    D3DXMATRIXA16 scale;
    FRotator rotator;

    vector<UObject*> allActorComponents;
    vector<UObject*> allSceneComponents;
  
private:
    friend class WorldContext;
};

