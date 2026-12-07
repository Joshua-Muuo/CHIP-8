#include "window.hpp"
#include "SFML/Window/Keyboard.hpp"
#include "imgui-SFML.h"
#include "imgui.h"

#include <numbers>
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

	loadSound(440);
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
	if(!mCurrentLoadedRom.empty())
		mCHIP8.run();

	ImGui::SFML::Update(mWindow, dt);
    mWindow.clear();


	if (mCHIP8.playingSound() && !mCurrentLoadedRom.empty() 
			&& mSound.getStatus() != sf::Sound::Status::Playing)
		mSound.play();

	else if (!mCHIP8.playingSound())
		mSound.stop();


	if (mCHIP8.playingSound())
		std::println("should be playing sound");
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

	static i32 tickSpeed{500};
	ImGui::Text("Current ROM: %s", mCurrentLoadedRom.c_str());
	ImGui::NewLine();

	ImGui::Text("Tick Speed");
	if(ImGui::SliderInt("##TickSpeed", &tickSpeed, 400, 1000) )
		mCHIP8.setTickSpeed(tickSpeed);
	ImGui::NewLine();

	const auto& currentRoms{mRomViewer.getCurrentRoms()};
	static i32 currentRom{};

	if (ImGui::BeginCombo("##RomSelector", currentRoms[currentRom].c_str())) // Second param is the preview label
	{
		for (i32 i{}; i < currentRoms.size(); ++i)
		{
			bool isSelected = (currentRom == i);
			if (ImGui::Selectable(currentRoms[i].c_str(), isSelected))
				currentRom = i;

			if (isSelected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndCombo();
	}

	if(ImGui::Button("Load ROM"))
	{
		mCurrentLoadedRom = currentRoms[currentRom];
		mCHIP8.reset();
		mCHIP8.loadROM(mCurrentLoadedRom);
	}

	if(ImGui::Button("Update ROMs"))
		mRomViewer.updateCurrentRoms();
	ImGui::End();

}

void Window::loadSound(f64 frequency)
{
	const u32 sampleRate{44100}, channelCount{1};
	const f64 duration{1.0}, amplitude{20000};

	const usize totalSamples{static_cast<usize>(sampleRate * duration * channelCount)};

	std::vector<i16> samples(totalSamples);
	for (usize i{}; i < samples.size(); ++i)
	{
		const f64 t{static_cast<f64>(i) / sampleRate};
		i16 sample{static_cast<i16>(amplitude * std::sin(2 * std::numbers::pi * frequency * t))};
		samples[i] = sample;
	}

	const std::vector<sf::SoundChannel> channelMap{
        sf::SoundChannel::Mono
    };
	if (!mSoundBuffer.loadFromSamples(samples.data(), samples.size(), channelCount, sampleRate, channelMap))
	{
		std::println(stderr, "Error loading audio");
		return;
	}

	mSound.setBuffer(mSoundBuffer);
	mSound.setLooping(true);
}

