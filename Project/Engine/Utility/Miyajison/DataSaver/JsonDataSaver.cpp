#include "PreCompileHeader.h"
#include "JsonDataSaver.h"
#include "../JsonDataLibrary/JsonDataLibrary.h"
#include "../FileObserver/JsonFileObserver.h"


Miyajison::DataSaver::DataSaver
(
    MiyajisonProof proof_,
    DataLibrary& lib_,
    FileObserver& fileObserver_
)
	:lib(lib_), fileObserver(fileObserver_)
{

}

void Miyajison::DataSaver::SaveAll()
{
    for (auto const& fileName : saveList)
    {
        WriteInFile(fileName);
    }

    saveList.clear();
}

void Miyajison::DataSaver::WriteInFile(std::string const& fileName_)
{
    //ダーティじゃなければスルー
    if (!fileObserver.IsDirty(fileName_)) return;

    //ダーティフラグを消す
    fileObserver.Clean(fileName_);

    auto const& path = lib.ToPath(fileName_);
    auto& jsonRoot = lib.Export(fileName_);

    std::ofstream ofs(path);

    ErrorMessageOutput::Abort::DetectError
    (
        ofs.is_open(),  
        path + "が開けない",
        "JsonDataSaver.cpp"
    );

    ofs << jsonRoot.dump(4);

    ErrorMessageOutput::Abort::DetectError
    (
        ofs.good(),
        path + "への書き込みに失敗",
        "JsonDataSaver.cpp"
    );

    Logger::ConsoleLog<Logger::kInfo>("Saved Json File: \"" + fileName_ + "\"" );
}


void Miyajison::DataSaver::Save(std::string const& fileName_)
{
    auto it = std::find(saveList.begin(), saveList.end(), fileName_);

#ifdef _DEBUG

    ErrorMessageOutput::Assert::DetectError
    (
        it != saveList.end(),
        fileName_ + ": saveListにこんなファイルが無い(えんじんのせい)",
        "JsonDataSaver.cpp"
    );

#endif // _DEBUG

    WriteInFile((*it));
}


void Miyajison::DataSaver::Add(std::string const& fileName_)
{
    //重複していなければ追加
    if (std::find(saveList.begin(), saveList.end(), fileName_) == saveList.end())
    {
        saveList.emplace_back(fileName_);
    }
}

void Miyajison::DataSaver::Reserve(size_t numJsonFiles_)
{
    saveList.reserve(numJsonFiles_);
}


