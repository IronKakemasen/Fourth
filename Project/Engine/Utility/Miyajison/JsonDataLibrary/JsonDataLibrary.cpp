#include "PreCompileHeader.h"
#include "JsonDataLibrary.h"

namespace
{
	auto const fileName = "JsonDataLibrary.cpp";
}

Miyajison::DataLibrary::DataLibrary(MiyajisonProof proof_)
{

}

void Miyajison::DataLibrary::Import
(
	std::string const& fileName_,
	nlohmann::json const& jsonData_,
	std::string const& filePath_
) 
{
#ifdef _DEBUG

	ErrorMessageOutput::Assert::DetectError
	(
		lib.find(fileName_) == lib.end(),
		fileName_ + "ファイル名被ってる",
		fileName
	);

#endif // DEBUG

	lib[fileName_] = jsonData_;
	fileName_Path[fileName_] = filePath_;

	Logger::Log("Import: " + fileName_, fileName);
}

std::string const& Miyajison::DataLibrary::ToPath(std::string const& fileName_)const
{
	return fileName_Path.at(fileName_);
}

std::map<std::string, nlohmann::json> const& Miyajison::DataLibrary::WatchLib()const
{
	return lib;
}


nlohmann::json& Miyajison::DataLibrary::Export(std::string const& fileName_)
{
	//さすがにジェーソンファイルが無いのはデバッグで確認するべきなので
#ifdef _DEBUG
	
	ErrorMessageOutput::Assert::DetectError
	(
		lib.find(fileName_) != lib.end(),
		fileName_ + "\nんなファイル無いんだわ",
		fileName
	);

#endif // DEBUG

	return lib[fileName_];
}
