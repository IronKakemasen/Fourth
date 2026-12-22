#pragma once
#include "../Miyajison.h"

class Miyajison::DataSaver
{
public:

	struct MiyajisonProof;

	DataSaver
	(
		MiyajisonProof proof_,
		DataLibrary& lib_, 
		FileObserver& fileObserver_
	);

	void SaveAll();
	void Add(std::string const& fileName_);
	void Save(std::string const& fileName_);

	void Reserve(size_t numJsonFiles_);

private:

	//実際にファイルに書き込む
	void WriteInFile(std::string const& fileName_);

	//データが書き込まれたファイルパスのキャッシュ
	std::vector<std::string> saveList;

	DataLibrary& lib;
	FileObserver& fileObserver;
};


struct Miyajison::DataSaver::MiyajisonProof
{
private:
	friend class Miyajison;
	explicit MiyajisonProof() = default;
};
