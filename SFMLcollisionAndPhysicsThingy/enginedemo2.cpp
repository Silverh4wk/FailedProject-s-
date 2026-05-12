#include <sfml/Graphics.hpp>
#include <iostream>
#include "player.h"
#include "Collision.h"
#include <sstream>
#include <random>
#include "timeslow.h"

std::random_device rd;  // a seed source for the random number engine
std::mt19937 gen(rd()); // mersenne_twister_engine seeded with rd()
std::uniform_int_distribution<> distrib(1200, 1340);

int winheight = 900;
int winwidth = 900;
float playerheight = 40;
float playerwidth = 40;



float maxVelX = 1;
float maxVelY = 5;

float accel = 3;
float drag = 0.2;


static void mechanism(Player& obj, float& moveSpeedx, float y) {
	if (obj.getX() < -40)
	{
		obj.setspawn(Vector2f((distrib(gen)), y));

	}
	else
	{
		obj.move(Vector2f((-moveSpeedx), 0));
		moveSpeedx *= 1.1;
	}
}

int main()
{
	Player platforms(Vector2f(250, 20));
	Player platform2(Vector2f(250, 20));

	Player platforms3(Vector2f(50, 50));
	platforms3.setspawn(Vector2f(500, 100));
	platforms3.fillcolor(Color::White);
	platforms3.setOutline(Color::Yellow, 6);

	Player platform4(Vector2f(75, 75));
	platform4.setspawn(Vector2f(500, 300));
	platform4.fillcolor(Color::White);
	platform4.setOutline(Color::Yellow, 6);
	
	Player platforms5(Vector2f(100, 100));
	platforms5.setspawn(Vector2f(500, 500));
	platforms5.fillcolor(Color::White);
	platforms5.setOutline(Color::Yellow, 9);
	Vector2f CurrentVelo;
	Vector2f dir;
	Clock clock;
	float multiplier = 144;
	sf::RenderWindow window;

	sf::Vector2i centerWindow((sf::VideoMode::getDesktopMode().width / 2) - 445, (sf::VideoMode::getDesktopMode().height / 2) - 480);

	platforms.setspawn(Vector2f(10, 750));

	timeslow time_slow;




	// a combined transform
	window.create(sf::VideoMode(winheight, winwidth), "SFML Gravity", sf::Style::Titlebar | sf::Style::Close);
	window.setPosition(centerWindow);
	window.setKeyRepeatEnabled(true);

	//Gravity Variables:
	const int groundHeight = 750;
	float gravitySpeed = 4;
	bool isJumping = false;



	sf::Font arial;
	arial.loadFromFile("ARIALNI.TTF");

	std::ostringstream ssScore;
	ssScore << "Score: " << clock.getElapsedTime().asMicroseconds();

	sf::Text lblScore;
	lblScore.setCharacterSize(20);
	lblScore.setPosition({ 50, 100 });
	lblScore.setFont(arial);
	lblScore.setFillColor(Color::White);
	lblScore.setString(ssScore.str());
	Player player({ playerwidth, playerheight });
	player.setspawn({ 50, 700 });

	Player box1(Vector2f(40, 40));
	box1.setspawn(Vector2f(950, 700));

	Player box2(Vector2f(40, 40));
	box2.setspawn(Vector2f(1200, 650));

	Player box3(Vector2f(40, 40));
	box3.setspawn(Vector2f(1200, 500));
	
	Player Grav_box(Vector2f(200, 50));
	Grav_box.setspawn(Vector2f(500, 650));
	Grav_box.fillcolor(Color::Transparent);
	Grav_box.setOutline(Color::White, 4);

	platform2.fillcolor(Color::Red);
	platform2.setspawn(Vector2f(10, 10));

	Player invborder(Vector2f(900, 10));
	invborder.fillcolor(Color::Transparent);
	collision c1(player.getshape());
	collision c2(box1.getshape());
	collision c3(box2.getshape());
	collision c4(platforms.getshape());
	collision c5(invborder.getshape());
	collision c6(platform2.getshape());
	collision c7(box3.getshape());
	collision c8(platforms3.getshape());
	collision c9(platform4.getshape());
	collision c10(platforms5.getshape());
	while (window.isOpen()) {
		static float moveSpeed = 4;
		float moveSpeedx = 5;
		auto deltaSeconds = clock.restart().asSeconds();

		sf::Event Event;

		dir = Vector2f(0, 0);

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			dir.y = 1.0f;
			if (CurrentVelo.y >- maxVelY)
			{
				CurrentVelo.y = - (accel * dir.y);
			}
			isJumping = true;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			dir.x = 1.0f;
			if (CurrentVelo.x < maxVelY)
			{
				CurrentVelo.x = accel * dir.x;
			}

		}

		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			dir.x = -1.0f;
			if (CurrentVelo.x > -maxVelX)
			{
				CurrentVelo.x = accel * dir.x;
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			dir.y = 1.0f;
			if (CurrentVelo.y < maxVelX)
			{
				CurrentVelo.y = accel * dir.y;
			}
		}

		// drag
		if (CurrentVelo.x > 0.0f)
		{
			CurrentVelo.x -= drag;
			if (CurrentVelo.x < 0.0f)
			{
				CurrentVelo.x = 0;
			}
		}
		else if (CurrentVelo.x < 0.0f)
		{
			CurrentVelo.x += drag;
			if (CurrentVelo.x > 0.0f)
			{
				CurrentVelo.x = 0;
			}
		}
		if (CurrentVelo.y > 0.0f)
		{
			CurrentVelo.y -= drag;
			if (CurrentVelo.y < 0.0f)
			{
				CurrentVelo.y = 0;
			}
		}
		else if (CurrentVelo.y < 0.0f)
		{
			CurrentVelo.y += drag;
			if (CurrentVelo.y > 0.0f)
			{
				CurrentVelo.y = 0;
			}
		}
		//move 
		player.move(Vector2f(CurrentVelo.x *deltaSeconds * multiplier, CurrentVelo.y *deltaSeconds *multiplier));

		//Event Loop:
		while (window.pollEvent(Event))
		{
			switch (Event.type) {

			case sf::Event::Closed:
				window.close();

			case sf::Event::KeyReleased:
				Keyboard::Key::Up;
				isJumping = false;
			}



		}

		//Gravity Logic:
		if (player.getY() < groundHeight && isJumping == false) {
			player.move({ 0, gravitySpeed });
		}
		if (player.getY() > groundHeight) {
			player.move({ 0, -5 });
		}
		std::cout << player.getposition().x <<  "   "
				  << player.getposition().y <<  "   "
		          << deltaSeconds << std::endl;
		mechanism(box2, moveSpeedx, 700);
		mechanism(box2, moveSpeedx, 630);
		mechanism(box3, moveSpeedx, 500);
		time_slow.slowtime(player, Grav_box,window);
		time_slow.slowtime(platforms5, Grav_box, window);
		c1.iscollided(c2, CurrentVelo.x) ? player.fillcolor(Color::Red) : player.fillcolor(Color::White);
		c1.iscollided(c3, CurrentVelo.x) ? player.fillcolor(Color::Red) : player.fillcolor(Color::White);
		c1.iscollided(c7, CurrentVelo.x) ? player.fillcolor(Color::Red) : player.fillcolor(Color::White);

		c1.iscollided(c5, 0);
		c1.iscollided(c8, 0.3);

		c8.iscollided(c9, 0.2);
		c9.iscollided(c10, 0.1);
		if (c1.iscollided(c4, 0))
		{
			gravitySpeed = -gravitySpeed;
			
		}
		else
		{
			gravitySpeed = -(-gravitySpeed);
		}
		if (c1.iscollided(c6, 0))
		{
			gravitySpeed = -gravitySpeed;
			

		}
		else
		{
			gravitySpeed = gravitySpeed;
		}

		window.clear();

		window.draw(lblScore);
		player.drawtowindow(window);
		box1.drawtowindow(window);
		box2.drawtowindow(window);
		box3.drawtowindow(window);
		Grav_box.drawtowindow(window);
		platforms3.drawtowindow(window);
		platforms.drawtowindow(window);
		invborder.drawtowindow(window);
		platform2.drawtowindow(window);
		platform4.drawtowindow(window);
		platforms5.drawtowindow(window);
		window.display();
	}
}