#include "stdafx.h"
#include "CInvader.h"

CInvader::CInvader()
{
	_shape = cv::Rect(0, 0, 40, 25);
	_velocity = cv::Point2f(40.f, 0);
	_lives = 1;
	_invader1 = cv::imread("invader1.bmp");
	_invader2 = cv::imread("invader2.bmp");
}

CInvader::~CInvader()
{
}

void CInvader::draw(cv::Mat& im, int frame)
{
	cv::Mat& sprite = frame ? _invader1 : _invader2;

	int x = (int)_position.x;
	int y = (int)_position.y;

	int w = std::min(sprite.cols, im.cols - x);
	int h = std::min(sprite.rows, im.rows - y);

	if (x < 0 || y < 0 || w <= 0 || h <= 0)
		return;

	sprite(cv::Rect(0, 0, w, h)).copyTo(im(cv::Rect(x, y, w, h)));

	_shape.x = (int)_position.x;
	_shape.y = (int)_position.y;
}