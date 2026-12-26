#include "PreCompileHeader.h"
#include "WriteNode.h"
#include "../NodeManiplater/JsonNodeManiplater.h"


#ifdef _DEBUG

WriteNode::WriteNode(nlohmann::json* node_, bool& dirtyFlag_ ,std::string path_)
    :node(node_), dirtyFlag(dirtyFlag_) , path(std::move(path_))
{

}
#else

WriteNode::WriteNode(nlohmann::json* node_, bool& dirtyFlag_)
    : node(node_), dirtyFlag(dirtyFlag_)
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

    return WriteNode(next, dirtyFlag ,path + "/" + key_);

#else

    return WriteNode(next, dirtyFlag);

#endif

}

WriteNode WriteNode::ClearObjectChild(std::string const& key_)
{
    nlohmann::json* next = node ? JsonNodeManiplater::ClearObjectChild(*node, key_) : nullptr;

#ifdef _DEBUG

    return WriteNode(next, dirtyFlag, path + "/" + key_);

#else

    return WriteNode(next, dirtyFlag);

#endif

}
