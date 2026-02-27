#include "stdafx.h"
#include "CGameObject.h"

void CGameObject::move(float time)
{
	_position += _velocity * time;
}

bool CGameObject::collide(CGameObject& obj)
{
	return false;
}

bool CGameObject::collide_wall(cv::Size board)
{
	return false;
}

void CGameObject::hit()
{
}

void CGameObject::draw(cv::Mat& im)
{
	_shape.x = _position.x;
	_shape.y = _position.y;
	cv::rectangle(im, _shape, cv::Scalar(255, 255, 255), -1);
}
