#include "stdafx.h"
#include "CGameObject.h"

void CGameObject::move(float time)
{
	_position += _velocity * time;
}

bool CGameObject::collide(CGameObject& obj)
{
	cv::Rect overlap = _shape & obj._shape;
	if(overlap.area() > 0)
	{
		return true;
	}
	else
		return false;
}

bool CGameObject::collide_wall(cv::Size board)
{
	if(_position.y <= 0 || _position.y + _shape.height >= board.height)
	{
		return true;
	}
	else if (_position.x <= 0 || _position.x + _shape.width >= board.width)
	{
		return true;
	}
	else
		return false;
}

void CGameObject::hit()
{
	_lives--;
}

void CGameObject::draw(cv::Mat& im)
{
	_shape.x = _position.x;
	_shape.y = _position.y;
	cv::rectangle(im, _shape, cv::Scalar(255, 255, 255), -1);
}
