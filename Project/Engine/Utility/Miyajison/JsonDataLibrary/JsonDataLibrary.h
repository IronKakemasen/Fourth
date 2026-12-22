#pragma once
#include "../Miyajison.h"


class Miyajison::DataLibrary
{
public:

	struct MiyajisonProof;

	DataLibrary(MiyajisonProof proof_);

	nlohmann::json& Export(std::string const& fileName_);

	void Import
	(
		std::string const& fileName_, 
		nlohmann::json const& jsonData_, 
		std::string const& filePath_
	);

	std::string const& ToPath(std::string const& fileName_)const;

	std::map<std::string, nlohmann::json> const& WatchLib()const;

private:

	std::map<std::string, nlohmann::json> lib;
	std::unordered_map<std::string, std::string> fileName_Path;
};


struct Miyajison::DataLibrary::MiyajisonProof
{
private:
	friend class Miyajison;
	explicit MiyajisonProof() = default;
};
