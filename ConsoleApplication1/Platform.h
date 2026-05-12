#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;


class platform
{
public:
	platform(float width, float height);
	~platform();
	void create_platform(RenderWindow &window, Event& event);

private:
	
	float height;
	float width;

};



