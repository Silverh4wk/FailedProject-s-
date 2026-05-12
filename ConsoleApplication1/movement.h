#pragma once
#include <SFML/Graphics.hpp>
class movement
{
private:
public:
    void moves(sf::Window& window, sf::RectangleShape& circle) {
     

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            circle.move(-5.0f, 0.0f);
            if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
            {
                sf::Vector2i mouse_pos = sf::Mouse::getPosition(window);
                circle.setPosition(static_cast<float>(mouse_pos.x), static_cast<float>(mouse_pos.y));
            }

        }
    
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        {
            circle.move(0.0f, 5.0f);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            circle.move(5.0f, 0.0f);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
            circle.move(0.0f, -5.0f);
        }
        if (circle.getPosition().y > 670)
        {
            circle.move(0.0f, -10.0f);
        }if (circle.getPosition().x > 1270)
        {
            circle.move(-10.0f, 0.0f);
        }
        if (circle.getPosition().y < 0)
        {
            circle.move(0.0f, .010);
        }if (circle.getPosition().x < 0)
        {
            circle.move(10.0f, 0.0f);
        }
    }
};

