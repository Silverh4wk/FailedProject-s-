#pragma once
#include "player.h"
#include <sfml/GpuPreference.hpp>
using namespace sf;
class timeslow
{
private: 

	float dt = 0.050507;
	float multiplier = 20;
	Vector2f currentvelocity;
public:
	void slowtime(Player & obj, Player& space, RenderWindow &window)
	{
		if (obj.getGlobalbound().intersects(space.getGlobalbound()))
		{
			window.setFramerateLimit(30);
		}
		else
			window.setFramerateLimit(144);
	};

};

