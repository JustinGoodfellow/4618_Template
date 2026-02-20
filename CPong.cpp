#include "stdafx.h"
#include "CPong.h"
#include "cvui.h"
#include <chrono>
#include <string>
#include <algorithm>
#include <mutex>
#include <condition_variable>


#define PADDLE_SPEED 10.f
#define PADDLE_OFFSET 50
#define BALL_COLOUR cv::Scalar(255,255,255)

CPong::CPong(cv::Size size, int port)
{
	cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_WARNING);
	control.init_com(port);
	_canvas = cv::Mat::zeros(size, CV_8UC3);
	cvui::init("Pong");
	_gui = cv::Point(25, 25);
	_ball = cv::Point((_canvas.cols / 2), (_canvas.rows / 2));
	_velocity = cv::Point(1, -1);
	_input = 50.f;
	_paddle1 = _canvas.rows / 2;
	_paddle2 = _canvas.rows / 2;
	_radius = 10;
	_lastframe = std::chrono::high_resolution_clock::now();
	_paddle_size.width = PADDLE_OFFSET / 2;
	_paddle_size.height = _canvas.rows / 4;
	_velocity_mult = 100;
}

CPong::CPong() : CPong(cv::Size(500, 500), 3)
{
}

CPong::~CPong()
{
	cv::destroyWindow("Pong");
}

void CPong::gpio(void)
{
	control.get_analog(JOYY_CHAN, _input);
}

void CPong::update(void)
{
	_paddle1 += static_cast<int>((_input - 50.f) / PADDLE_SPEED);
	_paddle1 = (std::max)(0, (std::min)(_paddle1, _canvas.rows - 1));

	_paddle2 = static_cast<int>(_ball.y);

	if (((_ball.x - PADDLE_OFFSET - _radius) <= 0) || ((_ball.x + PADDLE_OFFSET + _radius) >= _canvas.cols - 1))
	{
		_velocity.x *= -1;	
	}
	if ((_ball.y - _radius <= 0) || (_ball.y + _radius >= _canvas.rows - 1))
	{
		_velocity.y *= -1;
	}

	_ball += _velocity * _velocity_mult;
}

void CPong::draw(void)
{
	_canvas = cv::Mat::zeros(_canvas.size(), CV_8UC3);
	
	do {
		auto now = std::chrono::high_resolution_clock::now();
		std::chrono::duration<float> delta = now - _lastframe;
		_fps = 1.0f / delta.count();
	} while (_fps >= 60.0f);
	_lastframe = std::chrono::high_resolution_clock::now();

		cvui::text(_canvas, 10, 20, ("FPS: " + std::to_string((int)_fps)).c_str());
		cvui::text(_canvas, 10, 40, "Radius");
		cvui::trackbar(_canvas, 10, 50, 200, &_radius, 5, 100);
		cvui::text(_canvas, 10, 100, "Speed");
		cvui::trackbar(_canvas, 10, 110, 200, &_velocity_mult, 100, 400);

		cv::circle(_canvas, _ball, _radius, BALL_COLOUR, -1);
		cvui::update();
		cv::imshow("Pong", _canvas);
}