#pragma once
#include <string>
#include <vector>
#include <filesystem>

class RomViewer
{
public:
	RomViewer(const std::string& romsPath = "roms/");
	void updateCurrentRoms();
	const auto& getCurrentRoms();
	void changeRomPath(const std::string& romsPath);

private:
	std::vector<std::filesystem::path> mCurrentRoms{};
	std::string mRomsPath;
};
