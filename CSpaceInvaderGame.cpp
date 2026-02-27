#include "stdafx.h"
#include "CSpaceInvaderGame.h"
#include <atomic>
#include "cvui.h"

std::mutex _reset_game_mutex;
std::mutex _fire_mutex;

CSpaceInvaderGame::CSpaceInvaderGame(cv::Size size, int port)
{
	cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_WARNING);
	control.init_com(port);
	_canvas = cv::Mat::zeros(size, CV_8UC3);
	cvui::init("Space Invaders");

	for (int i = 1; i <= 5; i++)
	{
		for (int j = 1; j <= 11; j++)
		{
			CInvader invader;
			invader.set_pos(cv::Point2f((size.width * 0.2f) + (static_cast<float>(j) / 11.f) * (size.width * 0.6f),
										(size.height * 0.0f) + (static_cast<float>(i) / 5.f) * (size.height * 0.4f)));
			std::cout << "\nInvader " << i << ", " << j << " at " << invader.get_pos().x << ", " << invader.get_pos().y;
			_invaders.push_back(invader);
		}
	}
	_ship.set_pos(cv::Point2f(size.width / 2, size.height - 50));
	_score = 0;
	_fire = 0;
	_reset = 0;
	_input = 0.f;
	_delta_t = 0.f;
}

CSpaceInvaderGame::CSpaceInvaderGame() : CSpaceInvaderGame(cv::Size(1280, 720), 3)
{
}

CSpaceInvaderGame::~CSpaceInvaderGame()
{
	cv::destroyWindow("Space Invaders");
}

void CSpaceInvaderGame::gpio(void)
{
	control.get_analog(JOYX_CHAN, _input);
	if (control.get_button(BUTTON1_CHAN))
	{
		std::lock_guard<std::mutex> lock(_reset_game_mutex);
		_reset = 1;
	}
	if (control.get_button(BUTTON2_CHAN))
	{
		std::lock_guard<std::mutex> lock(_fire_mutex);
		_fire = 1;
	}
}

void CSpaceInvaderGame::update(void)
{
	if(_reset)
	{
		std::lock_guard<std::mutex> lock(_reset_game_mutex);
		std::cout << "\nRESET";
		_reset = 0;
	}
	if(_fire)
	{
		std::lock_guard<std::mutex> lock(_fire_mutex);

		CMissile player_missile(cv::Point2f(_ship.get_pos().x + 40.f, _ship.get_pos().y - 20.f), cv::Point2f(0.f, -300.f));
		_missiles.push_back(player_missile);

		std::cout << "\nFIRE";
		_fire = 0;
	}
	if(_input < 45.f)
	{
		_ship.set_pos(cv::Point2f(_ship.get_pos().x - 5.f, _ship.get_pos().y));
	}
	else if(_input > 55.f)
	{
		_ship.set_pos(cv::Point2f(_ship.get_pos().x + 5.f, _ship.get_pos().y));
	}

	for(auto& invader : _invaders)
	{
		invader.move(_delta_t);
	}
	for(auto& missile : _missiles)
	{
		missile.move(_delta_t);
	}
}

void CSpaceInvaderGame::draw(void)
{
	_canvas = cv::Mat::zeros(_canvas.size(), CV_8UC3);

	do {
		auto now = std::chrono::high_resolution_clock::now();
		std::chrono::duration<float> delta = now - _lastframe;
		_fps = 1.0f / delta.count();
		_delta_t = delta.count();
		Sleep(0.5);
	} while (_fps >= 30.0f);
	_lastframe = std::chrono::high_resolution_clock::now();

	cvui::text(_canvas, 10, 20, ("Score: " + std::to_string((int)_score)).c_str(), 1);
	cvui::text(_canvas, _canvas.cols / 2, 20, ("Missiles: " + std::to_string((int)_missiles.size())).c_str(), 1);
	cvui::text(_canvas, _canvas.cols - 150, 20, ("Lives: " + std::to_string((int)_ship.get_lives())).c_str(), 1);

	_ship.draw(_canvas);
	for (auto& invader : _invaders)
	{
		invader.draw(_canvas);
	}
	for(auto& missile : _missiles)
	{
		missile.draw(_canvas);
	}

	cvui::update();
	cv::imshow("Space Invaders", _canvas);
}
