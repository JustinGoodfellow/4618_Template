#include "stdafx.h"
#include "CSpaceInvaderGame.h"
#include <atomic>
#include "cvui.h"

#define MISSILE_SPEED 150.f

std::mutex _reset_game_mutex;
std::mutex _fire_mutex;

CSpaceInvaderGame::CSpaceInvaderGame(cv::Size size, int port)
{
	cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_WARNING);
	control.init_com(port);
	_canvas = cv::Mat::zeros(size, CV_8UC3);
	cvui::init("Space Invaders");
	init_invaders();
	_ship.set_pos(cv::Point2f(size.width / 2, size.height - 50));
	_score = 0;
	_fire = 0;
	_reset = 0;
	_input = 0.f;
	_delta_t = 0.f;
	_lastframe = std::chrono::high_resolution_clock::now();
	_anim_timer = 0.f;
	_frame = false;
}

CSpaceInvaderGame::CSpaceInvaderGame() : CSpaceInvaderGame(cv::Size(1280, 720), 3)
{
}

CSpaceInvaderGame::~CSpaceInvaderGame()
{
	cv::destroyWindow("Space Invaders");
}

void CSpaceInvaderGame::init_invaders(void)
{
	for (int i = 1; i <= 5; i++)
	{
		for (int j = 1; j <= 11; j++)
		{
			CInvader invader;
			invader.set_pos(cv::Point2f((_canvas.cols * 0.2f) + (static_cast<float>(j) / 11.f) * (_canvas.rows * 1.f),
				(_canvas.cols * 0.0f) + (static_cast<float>(i) / 5.f) * (_canvas.rows * 0.4f)));
			//std::cout << "\nInvader " << i << ", " << j << " at " << invader.get_pos().x << ", " << invader.get_pos().y;
			_invaders.push_back(invader);
		}
	}
}

//void CSpaceInvaderGame::gpio(void)
//{
//	control.get_analog(JOYX_CHAN, _input);
//	if (control.get_button(BUTTON1_CHAN))
//	{
//		std::lock_guard<std::mutex> lock(_reset_game_mutex);
//		_reset = 1;
//	}
//	if (control.get_button(BUTTON2_CHAN))
//	{
//		std::lock_guard<std::mutex> lock(_fire_mutex);
//		_fire = 1;
//	}
//}

void CSpaceInvaderGame::gpio(void)
{
	control.get_analog(JOYX_CHAN, _input);

	if (control.get_button(BUTTON1_CHAN))
	{
		std::lock_guard<std::mutex> lock(_reset_game_mutex);
		_reset = 1;
	}

	{
		std::lock_guard<std::mutex> lock(_fire_mutex);
		control.get_data(DIGITAL, BUTTON2_CHAN, _fire);
		_fire = _fire ? 0 : 1;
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

	_fire_cooldown -= _delta_t;
	if (_fire_cooldown < 0.f)
		_fire_cooldown = 0.f;

	//if(_fire)
	//{
	//	std::lock_guard<std::mutex> lock(_fire_mutex);

	//	CMissile player_missile(cv::Point2f(_ship.get_pos().x + 40.f, _ship.get_pos().y - 20.f), cv::Point2f(0.f, -MISSILE_SPEED));
	//	_missiles.push_back(player_missile);

	//	std::cout << "\nFIRE";
	//	_fire = 0;
	//}

	if (_fire && _fire_cooldown <= 0.0f)
	{
		std::lock_guard<std::mutex> lock(_fire_mutex);

		CMissile player_missile(
			cv::Point2f(_ship.get_pos().x + 40.f, _ship.get_pos().y - 20.f),
			cv::Point2f(0.f, -300.f)
		);

		_missiles.push_back(player_missile);

		_fire_cooldown = _fire_delay;
	}

	if(_input < 45.f)
	{
		_ship.set_pos(cv::Point2f(_ship.get_pos().x - 5.f, _ship.get_pos().y));
	}
	else if(_input > 55.f)
	{
		_ship.set_pos(cv::Point2f(_ship.get_pos().x + 5.f, _ship.get_pos().y));
	}

	bool wall_hit = false;
	for (auto& invader : _invaders)
	{
		invader.move(_delta_t);

		if (invader.collide_wall(_canvas.size()))
		{
			wall_hit = true;
		}
	}
	if (wall_hit)
	{
		for (auto& invader : _invaders)
		{
			if (invader.get_vel().x > 0)
			{
				invader.set_pos(cv::Point2f(invader.get_pos().x - 1.f, invader.get_pos().y + 20.f));
			}
			else if (invader.get_vel().x < 0)
			{
				invader.set_pos(cv::Point2f(invader.get_pos().x + 1.f, invader.get_pos().y + 20.f));
			}
			invader.set_vel(cv::Point2f(-invader.get_vel().x, invader.get_vel().y));
		}
	}
	for(auto& missile : _missiles)
	{
		missile.move(_delta_t);
		if (missile.collide_wall(_canvas.size()))
		{
			missile.set_lives(0);
		}
		else
		{
			if (missile.get_vel().y < 0)
			{
				for (auto& invader : _invaders)
				{
					if (missile.collide(invader))
					{
						missile.set_lives(0);
						invader.hit();
						_score += 10;
					}
				}
			}
			if (missile.get_vel().y > 0)
			{
				if (missile.collide(_ship))
				{
					missile.set_lives(0);
					_ship.hit();
				}
			}
		}
	}
	_missiles.erase(std::remove_if(_missiles.begin(), _missiles.end(), [](CMissile& m) { return m.get_lives() <= 0; }), _missiles.end());
	_invaders.erase(std::remove_if(_invaders.begin(), _invaders.end(), [](CInvader& i) { return i.get_lives() <= 0; }), _invaders.end());

	for (auto& invader : _invaders)
	{
		if ((rand() % 100000) < 5)
		{
			CMissile invader_missile(cv::Point2f(invader.get_pos().x + 20.f, invader.get_pos().y + 25.f), cv::Point2f(0.f, MISSILE_SPEED));
			_missiles.push_back(invader_missile);
		}
	}

	if (_invaders.size() == 0)
	{
		init_invaders();
	}
	if (_ship.get_lives() <= 0)
	{
		while (!_reset)
		{
			continue;
		}
		{
			std::lock_guard<std::mutex> lock(_reset_game_mutex);
			_reset = 0;
		}
		_score = 0;
		_missiles.clear();
		_invaders.clear();
		init_invaders();
		_ship.set_lives(3);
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

	if (!_ship.get_lives())
	{
		cvui::text(_canvas, _canvas.cols / 2 - 50, _canvas.rows / 2, "GAME OVER", 2, 0xff0000);
	}

	_ship.draw(_canvas);

	_anim_timer += _delta_t;
	if (_anim_timer > 1.f)
	{
		_frame = !_frame;
		_anim_timer = 0.f;
	}

	for (auto& invader : _invaders)
	{
		invader.draw(_canvas, _frame);
	}
	for(auto& missile : _missiles)
	{
		missile.draw(_canvas);
	}

	cvui::update();
	cv::imshow("Space Invaders", _canvas);
}
