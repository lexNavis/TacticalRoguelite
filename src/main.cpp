#include <iostream>
#include "ui/UIScreen.hpp"

using namespace std;

int main()
{
	UIScreen screen("Tactical roguelite", 1280, 720);
	screen.run();
	return 0;
}
