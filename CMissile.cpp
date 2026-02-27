#include "stdafx.h"
#include "CMissile.h"

CMissile::CMissile(cv::Point2f pos, cv::Point2f vel)
{
	_position = pos;
	_velocity = vel;
	_shape = cv::Rect(0, 0, 5, 25);
	_lives = 1;
}

CMissile::CMissile()
{
}

CMissile::~CMissile()
{
}
