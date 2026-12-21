#include "PreCompileHeader.h"
#include "JsonDataChecker.h"



std::string JsonDataChecker::ToPathString(std::string const& fileName_, std::vector<std::string> const& nest_)
{
    std::string path = fileName_;

    for (auto const& key : nest_)
    {
        path += "/" + key;
    }

    return path;
}

void JsonDataChecker::ReportError(std::string const& where_, std::string const& reason_)
{
    ErrorMessageOutput::Assert::OutputError(where_ + " : " + reason_, "JsonDataChecker.cpp");
}
