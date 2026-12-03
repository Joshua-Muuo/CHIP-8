#pragma once
#include <string>
#include <vector>

class RomViewer
{
public:
	RomViewer(const std::string& romsPath = "roms/");
	void updateCurrentRoms();
	const std::vector<std::string>& getCurrentRoms();
	void changeRomPath(const std::string& romsPath);
	const std::string& getRomPath();

private:
	std::vector<std::string> mCurrentRoms{};
	std::string mRomsPath;
};
