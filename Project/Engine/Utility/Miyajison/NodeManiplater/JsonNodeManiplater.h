#pragma once
#include "../../../../External/nlohmann/json.hpp"

class ReadNode;
class WriteNode;
class Miyajison;


class JsonNodeManiplater
{
	friend class ReadNode;
	friend class WriteNode;
	friend class Miyajison;


	//parent_直下のkey_を探す。1段だけ(読む側)
	//見つからない、parent_がnullptr、またはparent_がオブジェクトではない場合はnullptrを返す
	//ジェーソンには何も挿入しない
	static nlohmann::json const* FindChild(nlohmann::json const* parent_, std::string const& key_);

	//ノードを探す。もし見つからなければnullptrを返す(読む側)
	//ジェーソンには何も挿入しない
	static nlohmann::json const* FindNode(nlohmann::json const& root_, std::vector<std::string> const& nest_);

	//親直下のkey_をオブジェクトとして返す(書く側)
	//無い、またはnullなら空のオブジェクトを作って返す
	//オブジェクト以外の値が入っている場合は消さずにnullptrを返す
	static nlohmann::json* EnsureObjectChild(nlohmann::json& parent_, std::string const& key_);

	//取得したノードを空オブジェクトにして返す
	//書き込み用に使用
	static nlohmann::json* ClearObjectChild(nlohmann::json& parent_, std::string const& key_);
};

