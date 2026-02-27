#pragma once
#include "CGameObject.h"

class CMissile : public CGameObject
{
public:
	CMissile(cv::Size size);
	CMissile();
	~CMissile();
};
