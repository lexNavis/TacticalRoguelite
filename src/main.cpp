#include <iostream>
#include "core/Game.hpp"

using namespace std;

int main()
{
	Game game("Tactical roguelite", 1280, 720);
	game.run();
	return 0;
}
