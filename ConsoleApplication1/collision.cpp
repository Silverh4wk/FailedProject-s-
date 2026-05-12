#include "collision.h"

collision::collision(sf::RectangleShape& body)
: body(body)
{
}


bool collision::iscollided(collision& other, float away) 
{
 
    sf::Vector2f otherPosition    =     other.getPosition();
    sf::Vector2f OtherHalfSize    =     other.getHalfSize();
    sf::Vector2f thisPosition     =     getPosition();
    sf::Vector2f ThisHalfSize     =     getHalfSize();

    // distance between the two instances 
    float deltaX = otherPosition.x -  thisPosition.x;
    float deltaY = otherPosition.y - thisPosition.y;
    
    // calculate the intersection point

    float intersectionX = abs(deltaX) - (OtherHalfSize.x + OtherHalfSize.x);
    float intersectionY = abs(deltaY) - (OtherHalfSize.y + ThisHalfSize .y);
        away = std::min(std::max(away, 0.0f), 1.0f);
    
    if (intersectionX < 0.0f && intersectionY < 0.0f)
    {
        if (intersectionX > intersectionY) {
            if (deltaX > 0.0f)
            {
                Move(-intersectionX * (away - 1.0f), 0);
                other.Move(intersectionX * (away - 1.0f), 0);
                
            }
            else
            {
                Move(intersectionX * (away - 1.0f), 0);
                other.Move(-intersectionX * (away - 1.0f), 0);
            }
        }

        else{
            if (deltaY > 0.0f)
            {
                Move(0.0f,-intersectionY * (away - 1.0f));
                other.Move(0.0f,intersectionY * (away - 1.0f));
            }
            else
            {
                Move(0.0f,intersectionY * (away - 1.0f));
                other.Move(0.0f,-intersectionY * (away - 1.0f));
            }
        }
        return true;
    }
        
       
    return false;
}
