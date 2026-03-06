#pragma once
#include "CBase4618.h"
#include "CShip.h"
#include "CInvader.h"
#include "CMissile.h"

/**
*
* @brief Implementation of the Space Invaders game
*
* This class contains attributes and functions for running the Space Invaders game.
*
* @author Justin Goodfellow
*
*/
class CSpaceInvaderGame : public CBase4618
{
public:
	/** @brief Constructor for CSpaceInvaderGame class
	* 
	*@param size The size of the canvas for the game
	*@param port The COM port number for communication with the control board
	*/
	CSpaceInvaderGame(cv::Size size, int port);
	CSpaceInvaderGame();
	~CSpaceInvaderGame();
private:
	CShip _ship; ///< The player's ship
	std::vector<CInvader> _invaders; ///< The invaders in the game
	std::vector<CMissile> _missiles; ///< The missiles fired by the player's ship
	int _score; ///< The player's score
	int _fire; ///< Flag to indicate whether the player is firing a missile
	int _reset; ///< Flag to indicate whether the game should be reset
	float _input; ///< The input from the control board for moving the ship
	float _delta_t; ///< The time since the last frame was drawn
	float _fps; ///< The frames per second of the game
	std::chrono::high_resolution_clock::time_point _lastframe; ///< The time point of the last frame drawn
	float _anim_timer; ///< Timer for animating the invaders
	bool _frame; ///< The current frame number for animating the invaders
	float _fire_cooldown = 0.0f; ///< Timer for tracking the cooldown between firing missiles
	float _fire_delay = 0.25f; ///< The delay between firing missiles in seconds
	/** @brief Initializes the invaders in the game
	* 
	*@return void
	*/
	void init_invaders(void);

	/** @brief Handles GPIO inputs and outputs for the game
	* 
	*@return void
	*/
	void gpio(void);
	/** @brief Updates the game state
	* 
	*@return void
	*/
	void update(void);
	/** @brief Draws the game on the canvas
	* 
	*@return void
	*/
	void draw(void);
};

