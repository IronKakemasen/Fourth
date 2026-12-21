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


	//ノードを探す。もし見つからなければnullptrを返す(読む側)
	static nlohmann::json const* FindNode(nlohmann::json const& root_, std::vector<std::string> const& nest_);

	//親直下のkey_をオブジェクトとして返す(書く側)
	//無い、またはnullなら空のオブジェクトを作って返す
	//オブジェクト以外の値が入っている場合は消さずにnullptrを返す
	static nlohmann::json* EnsureObjectChild(nlohmann::json& parent_, std::string const& key_);

};

