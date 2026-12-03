#include "rom_viewer.hpp"

RomViewer::RomViewer(const std::string& romsPath):
mRomsPath{romsPath}
{
	updateCurrentRoms();
}

void RomViewer::updateCurrentRoms()
{
	namespace fs = std::filesystem;
	for (const auto& entry : fs::directory_iterator(mRomsPath))
	{
		if (!entry.is_regular_file())
			continue;

		fs::path entryPath{entry.path()};
		if (entryPath.extension() != ".rom" && entryPath.extension() != ".ch8")
			continue;

		mCurrentRoms.push_back(entry.path());
	}
}

const auto& RomViewer::getCurrentRoms()
{
	return mCurrentRoms;
}

void RomViewer::changeRomPath(const std::string& romsPath)
{
	mRomsPath = romsPath;
}


