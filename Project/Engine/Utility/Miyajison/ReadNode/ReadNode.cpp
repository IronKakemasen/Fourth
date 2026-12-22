#include "PreCompileHeader.h"
#include "ReadNode.h"
#include "../NodeManiplater/JsonNodeManiplater.h"


#ifdef _DEBUG
ReadNode::ReadNode(nlohmann::json const* node_, std::string path_)
    :node(node_), path(std::move(path_))
{

}

#else
ReadNode::ReadNode(nlohmann::json const* node_)
    : node(node_)
{

}

#endif

bool ReadNode::IsValid()const
{
    return node != nullptr;
}

bool ReadNode::HasChild(std::string const& key_)const
{
    return FindChild(key_) != nullptr;
}

ReadNode ReadNode::Child(std::string const& key_)const
{
    nlohmann::json const* next = FindChild(key_);

#ifdef _DEBUG

    return ReadNode(next, path + "/" + key_);

#else

    return ReadNode(next);

#endif

}

nlohmann::json const* ReadNode::FindChild(std::string const& key_)const
{
    return JsonNodeManiplater::FindChild(node, key_);
}


