#pragma once
#include "CGameObject.h"

class CMissile : public CGameObject
{
public:
	/** @brief Constructor for CMissile class
	* 
	*@param pos The initial position of the missile
	*@param vel The initial velocity of the missile
	*/
	CMissile(cv::Point2f pos, cv::Point2f vel);
	CMissile();
	~CMissile();
};
