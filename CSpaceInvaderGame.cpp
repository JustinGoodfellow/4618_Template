#include "stdafx.h"
#include "CSpaceInvaderGame.h"

CSpaceInvaderGame::CSpaceInvaderGame(cv::Size size, int port)
{
	for(int i = 0; i < 55; i++)
	{
		_invaders.push_back(CInvader(size, cv::Point2f(10 + (i%11)*20, 10 + (i/11)*20)));
	}
	
}

CSpaceInvaderGame::CSpaceInvaderGame()
{
}

CSpaceInvaderGame::~CSpaceInvaderGame()
{
}

void CSpaceInvaderGame::gpio(void)
{
}

void CSpaceInvaderGame::update(void)
{
}

void CSpaceInvaderGame::draw(void)
{
}
