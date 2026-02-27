#include "stdafx.h"
#include "CShip.h"

CShip::CShip()
{
	_position = cv::Point2f(640.f, 50.f);
	_lives = 3;
	_shape = cv::Rect(0, 0, 20, 10);
}

CShip::~CShip()
{
}
