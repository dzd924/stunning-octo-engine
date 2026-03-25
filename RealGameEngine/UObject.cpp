#include "UObject.h"
#include "AActor.h"
#include"GameEngine.h"

UObject::UObject()
{
	m_pDevice = GameEngine::GetDevice();
}

UObject::~UObject()
{
	EndPlay();
}
void UObject::BeginPlay()
{
}

void UObject::Init()
{
}

void UObject::Tick(float dt)
{
}

void UObject::Update()
{
}

void UObject::Render()
{
}

void UObject::EndPlay()
{
}
