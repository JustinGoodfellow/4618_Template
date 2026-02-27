#pragma once
#include "CGameObject.h"

class CInvader : public CGameObject
{
public:
	CInvader(cv::Size size, cv::Point2f position);
	CInvader();
	~CInvader();
};

