
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <iostream>

#ifdef SFML_SYSTEM_IOS
#include <SFML/Main.hpp>
#endif



int main()
{
    std::srand(static_cast<unsigned int>(std::time(NULL)));
    bool movePaddle = false;
    bool is_hit = false;
    bool move_next = false;
    // Define some constants
    const float pi = 3.14159f;
    const float gameWidth = 800;
    const float gameHeight = 600;
    const float ballRadius = 5;
    float ballspeed = -380;
    float ballAngle = 0.0f;
    float ReflectionAngle = static_cast<float>(std::rand() % 360) * 2.f * pi / 360.f;
    sf::Vector2f paddlespeed;
    paddlespeed.y = 30;

    float maxVelX = 8;
    float maxVelY = 8;
    sf::Vector2f CurrentVelocity;

     int counter = 0;
    float ai_reflex = 100;
    float accel = 4;
    float drag = 0.2;
    int ballhitcounter = 1;
    sf::Clock time;
    sf::Clock clock;
    sf::Clock Ai_timer;
    sf::CircleShape ball;
    sf::RectangleShape paddle;
    sf::RectangleShape paddle2;
    sf::Vector2f paddleSize;
    paddleSize.x = 20;
    paddleSize.y = 80;
    // ball 
    ball.setPosition (sf::Vector2f(gameWidth / 2, gameHeight / 2));
    ball.setRadius(ballRadius);

    //paddle

    paddle.setSize(paddleSize);
    paddle.setOrigin(sf::Vector2f(paddleSize.x/2, paddleSize.y/2));
    paddle.setPosition(sf::Vector2f(60,gameHeight/2));
    paddle.setOutlineColor(sf::Color::Green);
    paddle.setOutlineThickness(3);

    paddle2.setSize(paddleSize);
    paddle2.setOrigin(sf::Vector2f(paddleSize.x / 2, paddleSize.y / 2));
    paddle2.setPosition(sf::Vector2f(gameWidth-60, gameHeight / 2));
    // Create the window of the application
    sf::RenderWindow window(sf::VideoMode(static_cast<unsigned int>(gameWidth), static_cast<unsigned int>(gameHeight), 32), "Pong",
        sf::Style::Titlebar | sf::Style::Close);
   


    bool isPlaying = true;
    while (window.isOpen())
    {
        // Handle events
        sf::Event event;
        while (window.pollEvent(event))
        {
            window.setFramerateLimit(60);
            window.setVerticalSyncEnabled(true);
            // Window closed or escape key pressed: exit
            if ((event.type == sf::Event::Closed) ||
                ((event.type == sf::Event::KeyPressed) && (event.key.code == sf::Keyboard::Escape)))
            {
                window.close();
                break;
            }

            // Space key pressed: play
            if (((event.type == sf::Event::KeyPressed) && (event.key.code == sf::Keyboard::Space)))

            {
                if (!isPlaying)
                {
                    // (re)start the game
                    isPlaying = true;
                    time.restart();
                    sf::Texture bg;
                
                    //reset 
                    
                    ball.setPosition(gameWidth / 2.f, gameHeight / 2.f);
                    paddle.setPosition(sf::Vector2f(60, gameHeight / 2));
                    do
                    {
                        ballAngle = static_cast<float>(std::rand() % 360) * 2.f * pi / 360.f;
                    } while (std::abs(std::cos(ballAngle)) < 0.7f);
                }
            }
            
         
            // Window size changed, adjust view appropriately
            if (event.type == sf::Event::Resized)
            {
                sf::View view;
                view.setSize(gameWidth, gameHeight);
                view.setCenter(gameWidth / 2.f, gameHeight / 2.f);
                window.setView(view);
            }
        }

        if (isPlaying)
        {
            std::cout << clock.getElapsedTime().asSeconds() << std::endl;
            auto deltaSeconds = time.restart().asSeconds();
            float multiplyfactor = ballspeed * deltaSeconds;
            ball.move(std::cos(ballAngle) * multiplyfactor, std::sin(ballAngle) * multiplyfactor);

            // ball physics 
            if (ball.getPosition().x - ballRadius < 0.f)
            {
                isPlaying = false;
               

            }
            if (ball.getPosition().x + ballRadius > gameWidth)
            {
                isPlaying = false;
            }
            if (ball.getPosition().y - ballRadius < 0.f)
            {
                ballAngle = -ballAngle;
               
            }
            if (ball.getPosition().y + ballRadius > gameHeight)
            {
                ballAngle = -ballAngle;
            }
        
            //player physics
           
            switch (movePaddle)
            {
            case true:
                // Move paddle along the screen
                if (paddle.getPosition().x <= gameWidth - 65 && paddle.getPosition().y <= 90)
                {
                    paddle.move(paddlespeed.y, 0); // Move right
                    paddle.setRotation(90);

                }
                else if (paddle.getPosition().x >= gameWidth - 90 && paddle.getPosition().y < gameHeight - 90)
                {
                    paddle.move(0, paddlespeed.y); // Move down
                    paddle.setRotation(0);
                    if (counter == 2 || counter ==0)
                    {
                        movePaddle = true;
                        counter = 0;
                        
                    }
                    else
                        movePaddle = false;

                  
                }
                else if (paddle.getPosition().x > 60 && paddle.getPosition().y >= gameHeight - 90)
                {
                    paddle.move(-paddlespeed.y, 0); // Move left
                    paddle.setRotation(90);
                        
                }
                else if (paddle.getPosition().x <= 60 && paddle.getPosition().y > 90)
                {
                    paddle.move(0, -paddlespeed.y); // Move up
                    paddle.setRotation(0);
                    if (counter == 0)
                        movePaddle = false;
                }
                break;
            case false:
                if (ball.getPosition().y > paddle.getPosition().y)
                {
                    if (Ai_timer.getElapsedTime().asSeconds() < ai_reflex)
                    {
                        if (CurrentVelocity.y <= maxVelY)
                            CurrentVelocity.y += accel * deltaSeconds;
                        paddle.move(0,maxVelY);

                    }
                    Ai_timer.restart();
                }
                if (ball.getPosition().y < paddle.getPosition().y)
                {
                    if (Ai_timer.getElapsedTime().asSeconds() < ai_reflex)
                    {
                        if (CurrentVelocity.y <= maxVelY)
                            CurrentVelocity.y += accel * deltaSeconds;
                        paddle.move(0,-maxVelY);

                    }
                    Ai_timer.restart();
                }
                break;
            default:
                break;
            }
            
           
            // Right side
            if (ball.getPosition().x + ballRadius > paddle.getPosition().x - paddleSize.x / 2 &&
                ball.getPosition().x + ballRadius < paddle.getPosition().x &&
                ball.getPosition().y + ballRadius >= paddle.getPosition().y - paddleSize.y / 2 &&
                ball.getPosition().y - ballRadius <= paddle.getPosition().y + paddleSize.y / 2 
                && movePaddle == false)
            {

                if (ball.getPosition().y > paddle.getPosition().y)
                {
                    ballAngle = pi - ballAngle + static_cast<float>(std::rand() % 20) * pi / 180;
                }
                else
                    ballAngle = pi - ballAngle - static_cast<float>(std::rand() % 20) * pi / 180;
                ++counter;
                
                movePaddle = true;
                
                ballspeed *= 1.025;

                ballhitcounter += 2;
                
                ball.setPosition(paddle.getPosition().x - ballRadius - paddleSize.x / 2 - 0.1f, ball.getPosition().y);
                
                maxVelY += 1;
            }
           //left side
            if (ball.getPosition().x - ballRadius < paddle.getPosition().x + paddleSize.x / 2 &&
                ball.getPosition().x - ballRadius > paddle.getPosition().x &&
                ball.getPosition().y + ballRadius >= paddle.getPosition().y - paddleSize.y / 2 &&
                ball.getPosition().y - ballRadius <= paddle.getPosition().y + paddleSize.y / 2 
                && movePaddle == false)
                
            {
                movePaddle = true;
                ++counter;
                ballhitcounter+=2;
                if (ball.getPosition().y > paddle.getPosition().y)
                {
                    ballAngle = pi - ballAngle + static_cast<float>(std::rand() % 20) * pi / 180;
                }
                else
                    ballAngle = pi - ballAngle - static_cast<float>(std::rand() % 20) * pi / 180;
                ballspeed *=1.025;
                ball.setPosition(paddle.getPosition().x + ballRadius + paddleSize.x / 2 + 0.1f, ball.getPosition().y);
                maxVelY += 1;
            }
            
           
        }

        // Clear the window
        window.clear(sf::Color(0,0,30,255));
        window.draw(ball);
        window.draw(paddle);
        // Display things on screen
        window.display();
    }

    return EXIT_SUCCESS;
}
