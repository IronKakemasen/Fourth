#include "PreCompileHeader.h"
#include "JsonFileObserver.h"
#include "../JsonDataLibrary/JsonDataLibrary.h"


Miyajison::FileObserver::FileObserver(MiyajisonProof proof_)
{

}

bool Miyajison::FileObserver::IsDirty(std::string const& fileName_)const
{
#ifdef _DEBUG

	auto it = dirtyMap.find(fileName_);

	ErrorMessageOutput::Assert::DetectError
	(
		it != dirtyMap.end(),
		fileName_ + ": dirtyMapにこんなファイルが無い(えんじんのせい)",
		"JsonFileObserver.cpp"
	);

	return it->second;

#endif // _DEBUG

	return dirtyMap.at(fileName_);
}

void Miyajison::FileObserver::Clean(std::string const& fileName_)
{
	RefDirtyFlag(fileName_) = false;
}


bool& Miyajison::FileObserver::RefDirtyFlag(std::string const& fileName_)
{

#ifdef _DEBUG

	auto it = dirtyMap.find(fileName_);

	ErrorMessageOutput::Assert::DetectError
	(
		it != dirtyMap.end(),
		fileName_ + ": dirtyMapにこんなファイルが無い(えんじんのせい)",
		"JsonFileObserver.cpp"
	);

	return it->second;

#endif // _DEBUG

	return dirtyMap[fileName_];
}

void Miyajison::FileObserver::SetDirtyMap(DataLibrary& lib_)
{
	auto const& jsonDataLib = lib_.WatchLib();

	for (auto const& [name, data] : jsonDataLib)
	{
		dirtyMap[name] = false;
	}
}

