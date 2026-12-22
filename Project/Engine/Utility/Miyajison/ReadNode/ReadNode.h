#pragma once
#include "../DataChecker/JsonDataChecker.h"



class Miyajison;

class ReadNode
{
public:

	//指している階層が存在するか。falseのとき、Load系は既定値(DataType{}かdefault_)を返す
	bool IsValid()const;

	//この階層の直下にkey_が存在するか
	bool HasChild(std::string const& key_)const;

	//この階層の直下のkey_を読む
	//存在しない、または型が合わない場合は、デバッグではエラーを通知してDataType{}を返す
	template<typename DataType>
	DataType Load(std::string const& key_)const
	{

#ifdef _DEBUG

		JsonDataChecker::CheckDataType<DataType>();

#endif
		DataType result{};
		nlohmann::json const* target = FindChild(key_);

		if (!JsonDataChecker::TryGet(target, result))
		{
#ifdef _DEBUG

			JsonDataChecker::ReportError(path + "/" + key_, target ? "型が合いません" : "存在しません");

#endif
			return DataType{};
		}

		return result;
	}

	//既定値つきバージョン。存在しないときは、エラーにせず黙って既定値を返す
	//存在するが型が合わない場合は、デバッグではエラーを通知して既定値を返す
	template<typename DataType>
	DataType Load(std::string const& key_, DataType const& default_)const
	{
#ifdef _DEBUG

		JsonDataChecker::CheckDataType<DataType>();

#endif

		nlohmann::json const* target = FindChild(key_);

		//存在しないのは想定内なので、黙って既定値を返す
		if (!target) return default_;

		DataType result{};

		if (!JsonDataChecker::TryGet(target, result))
		{
#ifdef _DEBUG

			JsonDataChecker::ReportError(path + "/" + key_, "型が合いません");
#endif
			return default_;
		}

		return result;
	}

	//この階層の直下のkey_を新しいハンドルにして返す。存在しなければIsValid()がfalse
	ReadNode Child(std::string const& key_)const;

private:

	friend class Miyajison;

#ifdef _DEBUG

	ReadNode(nlohmann::json const* node_, std::string path_);

#else

	ReadNode(nlohmann::json const* node_);

#endif

	nlohmann::json const* FindChild(std::string const& key_)const;

	//Miyajisonから受け取った参照先ノード
	nlohmann::json const* node = nullptr;

#ifdef _DEBUG

	//エラーが起きたときにどこで起きたか表記するため
	std::string path;

#endif

};
