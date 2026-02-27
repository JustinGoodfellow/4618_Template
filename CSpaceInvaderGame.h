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
	int _fire_button;
	int _reset_button;

	void gpio(void);
	void update(void);
	void draw(void);
};

