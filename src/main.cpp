#include <print>
#include "window.hpp"

int main()
{
	std::println("Hello World!");

	Window window({.title = "CHIP8"});
	sf::Clock deltaTimeClock;
	while (window.isOpen())
	{
		window.pollEvents();
		window.draw(deltaTimeClock.restart());
	}

	return 0;
}    
