#include "PreCompileHeader.h"
#include "WriteNode.h"
#include "../NodeManiplater/JsonNodeManiplater.h"


#ifdef _DEBUG

WriteNode::WriteNode(nlohmann::json* node_, std::string path_)
    :node(node_), path(std::move(path_))
{

}
#else

WriteNode::WriteNode(nlohmann::json* node_)
    : node(node_)
{

}

#endif

bool WriteNode::IsValid()const
{
    return node != nullptr;
}

WriteNode WriteNode::CreateChild(std::string const& key_)
{
    nlohmann::json* next = node ? JsonNodeManiplater::EnsureObjectChild(*node, key_) : nullptr;

#ifdef _DEBUG

    if (node && !next)
    {
        JsonDataChecker::ReportError(path + "/" + key_, "オブジェクトではない値が入っているので階層を作れない");
    }

    return WriteNode(next, path + "/" + key_);

#else

    return WriteNode(next);

#endif

}
