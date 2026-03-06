#pragma once
#include "CBase4618.h"
#include "CShip.h"
#include "CInvader.h"
#include "CMissile.h"

class CSpaceInvaderGame : public CBase4618
{
public:
	CSpaceInvaderGame(cv::Size size, int port);
	CSpaceInvaderGame();
	~CSpaceInvaderGame();
private:
	CShip _ship;
	std::vector<CInvader> _invaders;
	std::vector<CMissile> _missiles;
	int _score;
	int _fire;
	int _reset;
	float _input;
	float _delta_t;
	float _fps;
	std::chrono::high_resolution_clock::time_point _lastframe;
	void init_invaders(void);

	void gpio(void);
	void update(void);
	void draw(void);
};

