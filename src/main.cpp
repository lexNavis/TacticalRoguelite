#include <iostream>
#include "ui/UIScreen.hpp"
#include "utils/PathUtils.hpp"

using namespace std;

int main()
{
    const auto executablePath = utils::getExecutablePath();

    const auto projectRoot = utils::findProjectRoot(
        executablePath,
        "TacticalRoguelite"
    );

    std::filesystem::current_path(projectRoot);
	UIScreen screen("Tactical roguelite", 1920, 1080);
	screen.run();
	return 0;
}
