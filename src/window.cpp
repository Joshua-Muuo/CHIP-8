#include "window.hpp"
#include "SFML/Window/Keyboard.hpp"
#include "imgui-SFML.h"
#include "imgui.h"
#include <print>

Window::Window(const Config& config)
{
    if (!config.width.has_value() || !config.height.has_value())
    {
        mWindow = sf::RenderWindow(
            sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), 
            config.title
        );
    
        std::println("Creating window of {} x {}", WINDOW_WIDTH, WINDOW_HEIGHT);
    }

    else
    {
        mWindow = sf::RenderWindow(
            sf::VideoMode({config.width.value(), config.height.value()}), 
            config.title
        );
    }

	if (!ImGui::SFML::Init(mWindow))
		std::println(stderr, "imgui-SFML could not be properly initialized");
}

Window::~Window()
{
	ImGui::SFML::Shutdown();
}

bool Window::isOpen()
{
    return mWindow.isOpen();
}

void Window::pollEvents()
{
    while (const std::optional event{mWindow.pollEvent()})
    {
		ImGui::SFML::ProcessEvent(mWindow, *event);
        if (event->is<sf::Event::Closed>()) 
            mWindow.close();
    }

	for (const auto& [key, keyValue] : mKeyMap)
		mCHIP8.setKey(keyValue, sf::Keyboard::isKeyPressed(key));
}

void Window::draw(const sf::Time& dt)
{
    mCHIP8.run();

	ImGui::SFML::Update(mWindow, dt);
    mWindow.clear();
	drawImguiWindow();
    drawDisplay();
	ImGui::SFML::Render(mWindow);
    mWindow.display();
}

void Window::drawDisplay()
{
    sf::RectangleShape rect{{PIXEL_SIZE, PIXEL_SIZE}};
    const auto& chip8Display{mCHIP8.getDisplay()};
    for (u32 y{}; y < CHIP8::ROWS; ++y)
    {
        for (u32 x{}; x < CHIP8::COLS; ++x)
        {
            u32 index{y * CHIP8::COLS + x};
            rect.setFillColor(chip8Display[index] ? sf::Color::White : sf::Color::Black);
            rect.setPosition(
					{
						static_cast<f32>(x * PIXEL_SIZE), 
						static_cast<f32>(y * PIXEL_SIZE)
					});
            mWindow.draw(rect);
        }
    }
}

void Window::drawImguiWindow()
{
	ImGui::Begin("Config Menu");

	ImGui::Text("Tick Speed");
	static i32 tickSpeed{500};
	if(ImGui::SliderInt("##TickSpeed", &tickSpeed, 400, 1000) )
	{
		mCHIP8.setTickSpeed(tickSpeed);
		std::println("Changed tick speed to {}", tickSpeed);
	}
	ImGui::NewLine();

	ImGui::Button("Click me");
	ImGui::End();

}

