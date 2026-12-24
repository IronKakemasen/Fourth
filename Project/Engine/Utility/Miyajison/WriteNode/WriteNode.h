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
	//ハンドルが無効な時はなにもせん。
	//key_ に対するオブジェクトが無ければ作成する
	template<typename DataType>
	void Write(std::string const& key_, DataType const& data_)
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
		dirtyFlag = true;
	}

	//この階層の直下のkey_を、新しいハンドルにして返す。存在しなければ空のオブジェクトを作る
	WriteNode CreateChild(std::string const& key_);

	//key_で指定された子ノードを空のオブジェクトに初期化して返す
	WriteNode ClearObjectChild(std::string const& key_);

private:

	friend class Miyajison;

#ifdef _DEBUG

	WriteNode(nlohmann::json* node_, bool& dirtyFlag_ , std::string path_);

#else

	WriteNode(nlohmann::json* node_, bool& dirtyFlag_);

#endif

	//Miyajisonから受け取った、書き込み先ノード
	nlohmann::json* node = nullptr;
	//FileObserverからわたされるダーティー判定
	bool& dirtyFlag;

#ifdef _DEBUG

	//エラーが起きたときにどこで起きたか表記するため
	std::string path;

#endif

};


