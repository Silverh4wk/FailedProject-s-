#include "collision.h"


collision::collision(sf::RectangleShape (*func))
    : body(*func)
{
}


bool collision::iscollided(collision& other, float away)
{

    sf::Vector2f otherPosition = other.getPosition();
    sf::Vector2f OtherHalfSize = other.getHalfSize();
    sf::Vector2f thisPosition = getPosition();
    sf::Vector2f ThisHalfSize = getHalfSize();

    float deltaX = otherPosition.x - thisPosition.x;
    float deltaY = otherPosition.y - thisPosition.y;

    float intersectionX = abs(deltaX) - (OtherHalfSize.x + OtherHalfSize.x);
    float intersectionY = abs(deltaY) - (OtherHalfSize.y + ThisHalfSize.y);

    if (intersectionX < 0.0f && intersectionY < 0.0f)
    
    {
        away = std::min(std::max(away, 0.0f), 1.0f);
        if (intersectionX > intersectionY) {
            if (deltaX > 0.0f)
            {
                Move(intersectionX * (1.0f - away ), 0);
                other.Move(-intersectionX * (away), 0);
         
                
            }
            else
            {
                Move(-intersectionX * (1.0f - away), 0);
                other.Move(intersectionX * (away ), 0);
            }
        }

        else {
            if (deltaY > 0.0f)
            {
                Move(0.0f, intersectionY * (1.0f - away));
                other.Move(0.0f, -intersectionY * (away ));
            }
            else
            {                                                                                                                                                                   
                Move(0.0f, -intersectionY * (1.0f- away ));
                other.Move(0.0f, intersectionY * (away ));
            }
        }
        return true;
    }


    return false;
}
