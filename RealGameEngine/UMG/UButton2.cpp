#include "UButton2.h"

bool UButton2::OnMouseButtonDown2()
{
    OutputDebugString(TEXT("2"));
    return false;
}

bool UButton2::OnMouseButtonUp(MouseType _type)
{
    OutputDebugString(TEXT("3"));
    return false;
}
