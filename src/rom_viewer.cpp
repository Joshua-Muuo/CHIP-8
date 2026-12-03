#include "rom_viewer.hpp"
#include <filesystem>

RomViewer::RomViewer(const std::string& romsPath):
mRomsPath{romsPath}
{
	updateCurrentRoms();
}

void RomViewer::updateCurrentRoms()
{
	namespace fs = std::filesystem;

	mCurrentRoms.clear();
	for (const auto& entry : fs::directory_iterator(mRomsPath))
	{
		if (!entry.is_regular_file())
			continue;

		fs::path entryPath{entry.path()};
		if (entryPath.extension() != ".rom" && entryPath.extension() != ".ch8")
			continue;

		mCurrentRoms.push_back(entryPath.string());
	}
}

const std::vector<std::string>& RomViewer::getCurrentRoms()
{
	return mCurrentRoms;
}

void RomViewer::changeRomPath(const std::string& romsPath)
{
	mRomsPath = romsPath;
}

const std::string& RomViewer::getRomPath()
{
	return mRomsPath;
}


