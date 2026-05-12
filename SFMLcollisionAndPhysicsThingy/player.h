#pragma once
#include <sfml/Graphics.hpp>
#include "movement.h"
#include "player.h"
#include "Collision.h"
using namespace sf;
class Player
{
private:
	RectangleShape player;
    bool is_jumping = false;


public:

	Player(Vector2f Size) 
	{
		player.setSize(Size);
		player.setFillColor(Color::Cyan);
	}
	
	void setspawn(Vector2f Pos) 
	{
		player.setPosition(Pos);
	
	}

    void setPosY(float y)
    {
        player.setPosition(Vector2f(this->getX(), y));

    }
    void getlocalbounds()
    {
        player.getGlobalBounds();

    }
    
    
    void setSize(Vector2f(size)) 
    {
        player.setSize(Vector2f(size));
    };

	void drawtowindow(RenderWindow& window) 
	{
        
		window.draw(player);
	
	}
    sf::FloatRect getGlobalbound()
    {
        return player.getGlobalBounds();
    }
    
    
    RectangleShape* getshape() 
    {
        return &player;
    
    };

    void move(sf::Vector2f  distance) {
        player.move(distance);
    }
    
    void fillcolor(Color s) {
        player.setFillColor(s);
    }

    void  setOutline(Color s, int t) {
        player.setOutlineColor(s);
        player.setOutlineThickness(t);
    }

    int getY() {
        return player.getPosition().y;
    }


    int getX() {
        return player.getPosition().x;
    }

    Vector2f getposition() 
    {
        return player.getPosition();
    }
   



   ~ Player()
    {
     
      
    }

};
