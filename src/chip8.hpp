#pragma once
#include <array>
#include <string>
#include <bitset>
#include "types.hpp"
#include "clock.hpp"

#define KB 1024

class CHIP8
{
public:
    static constexpr u32 ROWS{32}, COLS{64};
public:
    CHIP8();
    void loadROM(const std::string& romFile);
	
    const std::bitset<ROWS * COLS>& getDisplay();
	void setKey(u8 keyValue, bool pressed = true);
	void setTickSpeed(i32 instructionsPerSecond);

    void run();
	void reset();
	void pause();
	void unpause();

	bool playingSound();
private:
    static constexpr bool BLACK{0}, WHITE{1};
    static constexpr u32 FONT_LOCATION{0x050};
    static constexpr u32 PC_INITIAL{0x200};
    static constexpr u32 INSTRUCTIONS_PER_SECOND{500};
    static constexpr u32 NUM_OF_KEYS{16};
	static constexpr f32 FPS_MS{1000.0f / 60};

	enum class Registers
    {
        V0, V1, V2, V3, V4, V5, V6, V7, 
        V8, V9, VA, VB, VC, VD, VE, VF
    };
private:
    void initRAM();
    void fetch();
    void execute();
	u8& getRegister(const Registers& reg);
	const u8& getRegister(const Registers& reg) const;
private: 
    std::array<u8, 4 * KB> mMemory{};
    std::bitset<ROWS * COLS> mDisplay{};
    std::array<bool, 16> mKeyMap{};
    std::array<u8, 16> mRegisters{};
    std::array<u16, 16> mStack{};
    u16 mPC{}, mI{};
    u8 mDelayTimer{60}, mSoundTimer{60};
    u8 mSP{};
    u16 mCurrentOpCode{};

	u8 mKeyPressed;
	bool mWaitingForKeyPress{false}, mKeyJustPressed{false};
	Clock mTimerClock{FPS_MS}, mInstructionClock{1000.0 / INSTRUCTIONS_PER_SECOND};
};
