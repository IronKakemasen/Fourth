#include "PreCompileHeader.h"
#include "ReadNode.h"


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

bool ReadNode::Has(std::string const& key_)const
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
    if (!node || !node->is_object()) return nullptr;

    auto it = node->find(key_);

    if (it == node->end()) return nullptr;

    return &(*it);
}


