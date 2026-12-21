#pragma once
#include "../../../../External/nlohmann/json.hpp"
#include "../DataChecker/JsonDataChecker.h"

class Miyajison;


class WriteNode
{
public:

	//指している階層が有効かどうか
	bool IsValid()const;

	//この階層の直下のkey_にdata_を書く
	//もしkey_に対するオブジェクトが無ければなにもせん
	template<typename DataType>
	void Write(std::string const& key_, DataType const& data_);

	//この階層の直下のkey_を、新しいハンドルにして返す。存在しなければ空のオブジェクトを作る
	WriteNode CreateChild(std::string const& key_);

private:

	friend class Miyajison;

#ifdef _DEBUG

	WriteNode(nlohmann::json* node_, std::string path_);

#else

	WriteNode(nlohmann::json* node_);

#endif

	//Miyajisonから受け取った、書き込み先ノード
	nlohmann::json* node = nullptr;

#ifdef _DEBUG

	//エラーが起きたときにどこで起きたか表記するため
	std::string path;

#endif
};


template<typename DataType>
void WriteNode::Write(std::string const& key_, DataType const& data_)
{

#ifdef _DEBUG

	JsonDataChecker::CheckDataType<DataType>();

#endif

	if (!node)
	{
#ifdef _DEBUG

		JsonDataChecker::ReportError(path + "/" + key_, "無効なハンドルへの書き込み");

#endif
		return;
	}

	(*node)[key_] = data_;
}