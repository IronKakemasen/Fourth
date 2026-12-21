#include "PreCompileHeader.h"
#include "Miyajison.h"
#include "JsonDataLibrary/JsonDataLibrary.h"
#include "RegistryLoader/RegistryLoader.h"
#include "DataChecker/JsonDataChecker.h"


namespace
{
    auto const fileName = "Miyajison.cpp";
}

Miyajison::Miyajison()
{
    jsonDataLibrary.reset(new DataLibrary());
    Logger::Log("Instantiate: jsonDataLibrary", fileName);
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
        RegistryLoader::Load<RegistryLoader::RegistryFileType::kJsonFiles>();
    //変更保存リストのサイズを確保しておく
    saveList.reserve(fileName_Path.size());
    DataLibrary::HandleLicence licence;
    for (const auto& [key, value] : fileName_Path)
    {
        jsonDataLibrary->Import(licence, key, LoadJsonFile(value), value);
    }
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
    return jsonDataLibrary->Export(DataLibrary::HandleLicence{}, fileName_);
}

std::string const& Miyajison::ToFilePath(std::string const& fileName_)
{
    return jsonDataLibrary->ToPath(fileName_);
}

void Miyajison::SaveAll()
{
    for (auto const& fileName : saveList)
    {
        auto const& path = ToFilePath(fileName);
        auto& jsonRoot = PullJsonData(fileName);
        
        std::ofstream ofs(path);
        
        ErrorMessageOutput::Abort::DetectError
        (
            ofs.is_open(),
            path + "が開けない",
            "Miyajison.h"
        );
        
        ofs << jsonRoot.dump(4);
        
        ErrorMessageOutput::Abort::DetectError
        (
            ofs.good(),
            path + "への書き込みに失敗",
            "Miyajison.h"
        );
    }

    saveList.clear();
}

void Miyajison::AddToSaveList(std::string const& fileName_)
{
    if (std::find(saveList.begin(), saveList.end(), fileName_) == saveList.end())
    {
        saveList.emplace_back(fileName_);
    }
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
        return WriteNode(nullptr, JsonDataChecker::ToPathString(fileName_, nest_));

#else

        return WriteNode(nullptr);

#endif

    }

    for (auto const& key : nest_)
    {
        current = JsonNodeManiplater::EnsureObjectChild(*current, key);
      
        if (!current)
        {
#ifdef _DEBUG

            JsonDataChecker::ReportError(JsonDataChecker::ToPathString(fileName_, nest_), "途中の階層(" + key + ")がオブジェクトではない");

            return WriteNode(nullptr, JsonDataChecker::ToPathString(fileName_, nest_));

#else

            return WriteNode(nullptr);

#endif
        }
    }
    
    //そのファイルをSave()の対象にする
    AddToSaveList(fileName_);

#ifdef _DEBUG

    return WriteNode(current, JsonDataChecker::ToPathString(fileName_, nest_));

#else

    return WriteNode(current);

#endif
}
