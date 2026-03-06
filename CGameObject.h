#pragma once

/**
*
* @brief Base class game objects
*
* This class contains attributes and functions for game objects.
*
* @author Justin Goodfellow
*
*/
class CGameObject
{
protected:
	cv::Point2f _position; ///< The position of the object
	cv::Point2f _velocity; ///< The velocity of the object
	cv::Rect _shape; ///< The dimensions of the object
	int _lives; ///< The number of lives the object has
public:
	/** @brief Move function
	*
	*@param time The time since the last frame was drawn.
	*@return void
	*/
	void move(float time);
	/** @brief Collision function
	* 
	*@param obj The object to check for collision with.
	*@return bool True if the objects collide, false otherwise.
	*/
	bool collide(CGameObject& obj);
	/** @brief Wall collision function
	*
	*@param board The size of the board to check for collision with.
	*@return bool True if the objects collide, false otherwise.
	*/
	bool collide_wall(cv::Size board);
	/** @brief Hit function
	* 
	*@return void
	*/
	void hit();
	/** @brief Get lives function
	* 
	*@return int The number of lives the object has.
	*/
	int get_lives() { return _lives; }
	/** @brief Get velocity function
	*
	*@return cv::Point2f The velocity of the object.
	*/
	cv::Point2f get_vel() { return _velocity; }
	/** @brief Set velocity function
	* 
	*@param vel The velocity to set for the object.
	*@return void
	*/
	void set_vel(cv::Point2f vel) { _velocity = vel; }
	/** @brief Set lives function
	* 
	*@param lives The number of lives to set for the object.
	*@return void
	*/
	void set_lives(int lives) { _lives = lives; }
	/** @brief Set position function
	* 
	*@param pos The position to set for the object.
	*@return void
	*/
	void set_pos(cv::Point2f pos) { _position = pos; }
	/** @brief Get position function
	* 
	*@return cv::Point2f The position of the object.
	*/
	cv::Point2f get_pos() { return _position; }
	/** @brief Draw function
	*
	*@param im The image to draw the object on.
	*@return void
	*/
	void draw(cv::Mat &im);
};

