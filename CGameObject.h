#pragma once

class CGameObject
{
protected:
	cv::Point2f _position;
	cv::Point2f _velocity;
	cv::Rect _shape;
	int _lives;
public:
	void move(float time);
	bool collide(CGameObject& obj);
	bool collide_wall(cv::Size board);
	void hit();
	int get_lives() { return _lives; }
	cv::Point2f get_vel() { return _velocity; }
	void set_vel(cv::Point2f vel) { _velocity = vel; }
	void set_lives(int lives) { _lives = lives; }
	void set_pos(cv::Point2f pos) { _position = pos; }
	cv::Point2f get_pos() { return _position; }
	void draw(cv::Mat &im);
};

