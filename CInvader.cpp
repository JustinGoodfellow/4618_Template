#include "stdafx.h"
#include "CInvader.h"

CInvader::CInvader()
{
	_shape = cv::Rect(0, 0, 40, 25);
	//_velocity = cv::Point2f(1.f, 0);
	_lives = 1;
}

CInvader::~CInvader()
{
}
