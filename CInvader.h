#pragma once
#include "CGameObject.h"

class CInvader : public CGameObject
{
public:
	CInvader();
	~CInvader();
	/** @brief Draw function
	* 
	*@param canvas The canvas to draw the invader on.
	*@param frame The current frame of the animation.
	*@return void
	*/
	void draw(cv::Mat& canvas, int frame);
private:
	cv::Mat _invader1; ///< The first image of the invader animation.
	cv::Mat _invader2; ///< The second image of the invader animation.
};

