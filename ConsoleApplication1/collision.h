#pragma once
#include <SFML/Graphics.hpp>
class collision
{
public:
	collision(sf::RectangleShape &body);

	void Move(float dx, float dy) {
	
		body.move(dx, dy);
	
	}
	
	bool iscollided(collision& other, float away);
	
	sf::Vector2f getPosition() { 
		return body.getPosition();
	}
	
	sf::Vector2f getHalfSize() 
	{ 
		return (body.getSize() / 2.0f); 

	}
private:
	sf::RectangleShape &body;

};


