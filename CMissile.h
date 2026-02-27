#pragma once
#include "CGameObject.h"

class CMissile : public CGameObject
{
public:
	CMissile(cv::Point2f pos, cv::Point2f vel);
	CMissile();
	~CMissile();
};
