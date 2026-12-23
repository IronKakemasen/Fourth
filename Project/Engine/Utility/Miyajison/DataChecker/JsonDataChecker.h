#pragma once
#include "../../../../External/nlohmann/json.hpp"

class ReadNode;
class WriteNode;
class Miyajison;

class JsonDataChecker
{
	friend class ReadNode;
	friend class WriteNode;
	friend class Miyajison;

	//データが取り出せたかどうかを返す
	template<typename DataType>
	static bool TryGet(nlohmann::json const* node_, DataType& out_)
	{
		if (!node_) return false;

		try
		{
			out_ = node_->get<DataType>();
			return true;
		}
		catch (nlohmann::json::exception const&)
		{
			return false;
		}
	}

	//エラーメッセージ用の経路文字列。"ファイル名/階層/階層"
	static std::string ToPathString(std::string const& fileName_, std::vector<std::string> const& nest_);

	//エラーを通知する
	static void ReportError(std::string const& where_, std::string const& reason_);

	template<typename DataType>
	static void CheckDataType()
	{
		static_assert
		(
			std::is_same_v<DataType, std::string>				||
			std::is_same_v<DataType, int>						||
			std::is_same_v<DataType, bool>						||
			std::is_same_v<DataType, double>					||
			std::is_same_v<DataType, float>						||
			std::is_same_v<DataType, UINT>						||
			std::is_same_v<DataType, std::vector<std::string>>	||
			std::is_same_v<DataType, std::vector<int>>			||
			std::is_same_v<DataType, std::vector<UINT>>			||
			std::is_same_v<DataType, std::vector<bool>>			||
			std::is_same_v<DataType, std::vector<double>>		||
			std::is_same_v<DataType, std::vector<float>>		||
			std::is_same_v<DataType, std::vector<std::vector<float>>> ||
			std::is_same_v<DataType, std::vector<std::vector<std::string>>>,

			"Invalid data type detected"
		);
	}

	//ネストが空かどうかチェックする
	static void CheckWhetherNestIsEmpty(std::string const& fileName_, std::vector<std::string> const& nest_)
	{
#ifdef _DEBUG

		if constexpr (!ProjectConfig::Debug::kEnableJsonDataCheck) return;

		ErrorMessageOutput::Assert::DetectError
		(
			!nest_.empty(),
			fileName_ + "へのデータ書き込み失敗(引数のネストが空)",
			"Miyajison.h"
		);

#endif // _DEBUG

	}

	//簡易チェック
	template<typename DataType>
	static void CheckSimply(std::string const& fileName_, std::vector<std::string> const& nest_)
	{
		CheckDataType<DataType>();
		CheckWhetherNestIsEmpty(fileName_, nest_);
	}


};

