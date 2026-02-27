#include "stdafx.h"
#include "CGameObject.h"

void CGameObject::move()
{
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
}
