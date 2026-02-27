#include "stdafx.h"
#include "CShip.h"


CShip::CShip()
{
	_shape = cv::Rect(0, 0, 80, 30);
	_lives = 3;
}

CShip::~CShip()
{
}
