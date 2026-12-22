#include "PreCompileHeader.h"
#include "Miyajison.h"
#include "JsonDataLibrary/JsonDataLibrary.h"
#include "RegistryLoader/RegistryLoader.h"
#include "DataChecker/JsonDataChecker.h"
#include "FileObserver/JsonFileObserver.h"
#include "DataSaver/JsonDataSaver.h"

namespace
{
    auto const fileName = "Miyajison.cpp";
}

Miyajison::Miyajison()
{
    jsonDataLibrary = std::make_unique<DataLibrary>(DataLibrary::MiyajisonProof{});
    Logger::Log("Instantiate: jsonDataLibrary", fileName);

    fileObserver = std::make_unique<FileObserver>(FileObserver::MiyajisonProof{});
    Logger::Log("Instantiate: FileObserver", fileName);

    dataSaver = std::make_unique<DataSaver>
    (
        DataSaver::MiyajisonProof{} ,
        *jsonDataLibrary,
        *fileObserver
    );
    Logger::Log("Instantiate: DataSaver", fileName);

    //レジストリーに登録してある全てのファイルを読み込み、そのルートを所持しておく
    LoadAllJsonFiles();

}

Miyajison* Miyajison::Get()
{
    static Miyajison Miyajison;
    return &Miyajison;
}

///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Miyajison::LoadAllJsonFiles()
{
    //レジストリーファイルに登録されているジェーソンファイルを読み込む
    std::unordered_map<std::string, std::string> fileName_Path =
        RegistryLoader::Load<RegistryLoader::FileType::kJsonFiles>();

    //変更保存リストのサイズを確保しておく
    dataSaver->Reserve(fileName_Path.size());

    //レジストリーに登録してあるジェーソンファイルを取り込む
    for (const auto& [key, value] : fileName_Path)
    {
        jsonDataLibrary->Import(key, LoadJsonFile(value), value);
    }

    //オブザーバーのダーティマップをセットする
    fileObserver->SetDirtyMap(*jsonDataLibrary);

}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
nlohmann::json Miyajison::LoadJsonFile(std::string const& filePath_)
{
    std::ifstream file(filePath_);
    ErrorMessageOutput::Abort::DetectError
    (
        file.is_open(),
        filePath_ + "こんなファイルはねぇよ！他所をあたりな",
        fileName
    );

    nlohmann::json jsonData;
    file >> jsonData;

    return jsonData;
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
nlohmann::json& Miyajison::PullJsonData(std::string const& fileName_)
{
    return jsonDataLibrary->Export(fileName_);
}

void Miyajison::SaveAll()
{
    dataSaver->SaveAll();
}

void Miyajison::Save(std::string const& fileName_)
{
    dataSaver->Save(fileName_);
}

void Miyajison::AddToSaveList(std::string const& fileName_)
{
    dataSaver->Add(fileName_);
}

ReadNode Miyajison::OpenRead(std::string const& fileName_, std::vector<std::string> const& nest_)
{
    nlohmann::json const* node = JsonNodeManiplater::FindNode(PullJsonData(fileName_), nest_);

#ifdef _DEBUG

    return ReadNode(node, JsonDataChecker::ToPathString(fileName_, nest_));

#else
    
    return ReadNode(node);

#endif
}

WriteNode Miyajison::OpenWrite(std::string const& fileName_, std::vector<std::string> const& nest_)
{
    nlohmann::json* current = &PullJsonData(fileName_);

    //ルートが{} 形式のオブジェクトでなければ書き込みを拒否
    if (!current->is_object())
    {

#ifdef _DEBUG

        JsonDataChecker::ReportError(fileName_, "ファイル全体がオブジェクトではない");
        return WriteNode
        (
            nullptr, 
            fileObserver->RefDirtyFlag(fileName_),
            JsonDataChecker::ToPathString(fileName_, nest_)
        );

#else

        return WriteNode(nullptr, fileObserver->RefDirtyFlag(fileName_));

#endif

    }

    for (auto const& key : nest_)
    {
        current = JsonNodeManiplater::EnsureObjectChild(*current, key);
      
        if (!current)
        {

#ifdef _DEBUG

            JsonDataChecker::ReportError(JsonDataChecker::ToPathString(fileName_, nest_), "途中の階層(" + key + ")がオブジェクトではない");

            return WriteNode
            (
                nullptr,
                fileObserver->RefDirtyFlag(fileName_),
                JsonDataChecker::ToPathString(fileName_, nest_)
            );

#else

            return WriteNode(nullptr, fileObserver->RefDirtyFlag(fileName_));

#endif

        }
    }
    
    //そのファイルをSave()の対象にする
    AddToSaveList(fileName_);

#ifdef _DEBUG

    return WriteNode
    (
        current, 
        fileObserver->RefDirtyFlag(fileName_),
        JsonDataChecker::ToPathString(fileName_, nest_)
    );

#else

    return WriteNode(current, fileObserver->RefDirtyFlag(fileName_));

#endif
}

void Miyajison::MarkAsDirty(std::string const& fileName_)
{
    fileObserver->RefDirtyFlag(fileName_) = true;
}

bool Miyajison::IsDirty(std::string const& fileName_)const
{
    return fileObserver->IsDirty(fileName_);
}
