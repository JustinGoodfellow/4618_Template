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
	_paddle1_pos = _canvas.rows / 2;
	_paddle2_pos = _canvas.rows / 2;
	_radius = 10;
	_lastframe = std::chrono::high_resolution_clock::now();
	_paddle_size.width = PADDLE_OFFSET / 2;
	_paddle_size.height = _canvas.rows / 4;
	_velocity_mult = 100;
	_score1 = 0;
	_score2 = 0;
	_game_over = 0;
	_reset = 0;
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
	_reset = control.get_button(BUTTON2_CHAN);
}

void CPong::update(void)
{
	if (_reset == 1)
	{
		_ball = cv::Point((_canvas.cols / 2), (_canvas.rows / 2));
		_velocity = cv::Point(1, -1);
		_paddle1_pos = _canvas.rows / 2;
		_paddle2_pos = _canvas.rows / 2;
		_reset = 0;
	}

	_paddle1_pos -= static_cast<int>((_input - 50.f) / PADDLE_SPEED);
	_paddle1_pos = (std::max)(0, (std::min)(_paddle1_pos, _canvas.rows - _paddle_size.height));

	_paddle2_pos = static_cast<int>(_ball.y - (_paddle_size.height / 2));
	_paddle2_pos = (std::max)(0, (std::min)(_paddle2_pos, _canvas.rows - _paddle_size.height));

	_paddle1 = cv::Rect(PADDLE_OFFSET, _paddle1_pos, _paddle_size.width, _paddle_size.height);
	_paddle2 = cv::Rect((_canvas.cols - PADDLE_OFFSET), _paddle2_pos, _paddle_size.width, _paddle_size.height);
	_ball_hitbox = cv::Rect((_ball.x - _radius), (_ball.y - _radius), (_radius * 2), (_radius * 2));

	if ((_ball.x - PADDLE_OFFSET - _radius - _paddle_size.width) <= 0)
	{
		if (_ball.y + _radius > _paddle1_pos && _ball.y - _radius < _paddle1_pos + _paddle_size.height)
		{
			_velocity.x = abs(_velocity.x);
		}
	}
	if ((_ball.x + PADDLE_OFFSET + _radius) >= _canvas.cols)
	{
		if (_ball.y + _radius > _paddle2_pos && _ball.y - _radius < _paddle2_pos + _paddle_size.height) 
		{
			_velocity.x = abs(_velocity.x) * -1;
		}
	}
	if (_ball.y - _radius <= 0)
	{
		_velocity.y = abs(_velocity.y);
	}
	if (_ball.y + _radius >= _canvas.rows - 1)
	{
		_velocity.y = abs(_velocity.y) * -1;
	}

	_ball += _velocity * _velocity_mult * (1 / _fps);

	if (_ball.x > _canvas.cols - PADDLE_OFFSET)
	{
		_ball = cv::Point((_canvas.cols / 2), (_canvas.rows / 2));
		_score1++;
	}
	if (_ball.x < 0 + PADDLE_OFFSET)
	{
		_ball = cv::Point((_canvas.cols / 2), (_canvas.rows / 2));
		_score2++;
	}
	if (_score1 >= 5 || _score2 >= 5)
	{
		_game_over = 1;
		while (_reset == 0)
		{
			continue;
		}
		_game_over = 0;
		_score1 = 0;
		_score2 = 0;
	}
}

void CPong::draw(void)
{
	_canvas = cv::Mat::zeros(_canvas.size(), CV_8UC3);
	
	do {
		auto now = std::chrono::high_resolution_clock::now();
		std::chrono::duration<float> delta = now - _lastframe;
		_fps = 1.0f / delta.count();
		Sleep(0.5);
	} while (_fps >= 30.0f);
	_lastframe = std::chrono::high_resolution_clock::now();

		cvui::text(_canvas, 10, 20, ("FPS: " + std::to_string((int)_fps)).c_str());
		cvui::text(_canvas, 10, 40, "Radius");
		cvui::trackbar(_canvas, 10, 50, 200, &_radius, 5, 100);
		cvui::text(_canvas, 10, 100, "Speed");
		cvui::trackbar(_canvas, 10, 110, 200, &_velocity_mult, 100, 400);
		cvui::text(_canvas, (_canvas.cols / 2) - 100, 100, std::to_string((int)_score1).c_str(), 1);
		cvui::text(_canvas, (_canvas.cols / 2) + 100, 100, std::to_string((int)_score2).c_str(), 1);

		if (_game_over == 1)
		{
			cvui::text(_canvas, _canvas.cols / 2, _canvas.rows / 2, "GAME OVER", 2);
		}

		cv::circle(_canvas, _ball, _radius, BALL_COLOUR, -1);

		cv::rectangle(_canvas, _paddle1, BALL_COLOUR, -1);
		cv::rectangle(_canvas, _paddle2, BALL_COLOUR, -1);
		cvui::update();
		cv::imshow("Pong", _canvas);
}