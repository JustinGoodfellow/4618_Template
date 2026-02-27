#pragma once
#include "CBase4618.h"

/**
*
* @brief Implements the game pong
*
* This class implements pong
*
* @author Justin Goodfellow
*
*/
class CPong : public CBase4618
{
public:
	/** @brief Constructor for CPong class
	*
	*@param size The size of the canvas for pong
	*@param port The COM port number for communication with the control board
	*/
	CPong(cv::Size size, int port);
	CPong();
	~CPong();
private:
	cv::Point _gui; ///< The position offset for GUI elements
	cv::Point _ball; ///< The position of the ball
	cv::Point _velocity; ///< The velocity of the ball
	int _velocity_mult; ///< The multiplier for the ball's velocity
	int _radius; ///< The radius of the ball
	float _input; ///< The input from the joystick
	int _paddle1_pos; ///< The position of the player's paddle
	int _paddle2_pos; ///< The position of the computer's paddle
	cv::Rect _paddle1; ///< The hitbox of the player's paddle
	cv::Rect _paddle2; ///< The hitbox of the computer's paddle
	cv::Rect _ball_hitbox; ///< The hitbox of the ball
	cv::Size _paddle_size; ///< The size of the paddles
	int _score1; ///< Player's score
	int _score2; ///< Computer's score
	int _game_over; ///< Non-zero when the game is over
	int _reset; ///< Non-zero when a reset has been requested
	float _fps; ///< Current frames-per-second measurement
	int _framecount; ///< Frame counter used when calculating `_fps`
	std::chrono::high_resolution_clock::time_point _lastframe; ///< Timestamp of the last frame update

	/**
	 * @brief Read or write GPIO / control-board state.
	 *
	 * Handles communication with the control board for reading pushbutton and joystick input
	 */
	void gpio(void);

	/**
	 * @brief Update the game state for the next frame.
	 *
	 * Processes input, moves the ball and paddles, resolves collisions,
	 * updates scores, and manages game-over/reset state.
	 */
	void update(void);

	/**
	 * @brief Render the current game state to the canvas.
	 *
	 * Draws paddles, ball, scores and any GUI overlays.
	 */
	void draw(void);
};
