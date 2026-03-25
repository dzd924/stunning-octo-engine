#pragma once
#include "map"
template<typename T>
class TSingelton
{
public:
	static T* GetInstance()
	{
		static T t;
		return &t;
	}
protected:
private:
};

