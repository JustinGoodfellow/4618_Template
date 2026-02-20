#pragma once
#include "CBase4618.h"

class CPong : public CBase4618
{
public:
	CPong(cv::Size size, int port);
	CPong();
	~CPong();
private:
	cv::Point _gui;
	cv::Point _ball;
	cv::Point _velocity;
	int _velocity_mult;
	int _radius;
	float _input;
	int _paddle1;
	int _paddle2;
	cv::Size _paddle_size;
	float _fps;
	int _framecount;
	std::chrono::high_resolution_clock::time_point _lastframe;
	void gpio(void);
	void update(void);
	void draw(void);
};
