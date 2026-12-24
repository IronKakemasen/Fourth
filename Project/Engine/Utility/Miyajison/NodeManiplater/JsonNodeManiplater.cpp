#include "PreCompileHeader.h"
#include "JsonNodeManiplater.h"


nlohmann::json* JsonNodeManiplater::EnsureObjectChild(nlohmann::json& parent_, std::string const& key_)
{
    auto it = parent_.find(key_);

    //存在しない、またはnull(過去に読み取りで挿入されてしまったもの)なら、空のオブジェクトにする
    if (it == parent_.end() || it->is_null())
    {
        return &(parent_[key_] = nlohmann::json::object());
    }

    //オブジェクトではない値は消さずに諦める
    return it->is_object() ? &(*it) : nullptr;
}

nlohmann::json* JsonNodeManiplater::ClearObjectChild(nlohmann::json& parent_, std::string const& key_)
{
    return &(parent_[key_] = nlohmann::json::object());
}

nlohmann::json const* JsonNodeManiplater::FindChild
(
    nlohmann::json const* parent_,
    std::string const& key_
)
{
    //オブジェクトでなければリターン
    if (!parent_ || !parent_->is_object()) return nullptr;
    auto it = parent_->find(key_);
    
    if (it == parent_->end()) return nullptr;
    
    return &(*it);
}

nlohmann::json const* JsonNodeManiplater::FindNode
(
    nlohmann::json const& root_,
    std::vector<std::string> const& nest_
)
{
    //1段ずつFindChild()で辿る。途中で見つからなければnullをかえす
    nlohmann::json const* current = &root_;

    for (auto const& key : nest_)
    {
        current = FindChild(current, key);
        if (!current) return nullptr;
    }

    return current;
}



