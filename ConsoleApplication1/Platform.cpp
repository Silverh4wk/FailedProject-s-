#include "Platform.h"
#include <iostream>
platform::platform(float height, float width)
	: height(height),
	width(width)
{
}

platform::~platform()
{
}

void platform::create_platform(RenderWindow& Window, Event& event)
{
	RectangleShape box(Vector2f(height, width));

	box.setFillColor(Color::White);
	box.setOrigin(height / 2, width / 2);
	if (Keyboard::isKeyPressed(Keyboard::C))
	{
	  box.setPosition(Vector2f(Mouse::getPosition(Window)));
	}

		Window.draw(box);
}