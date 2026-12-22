#pragma once
#include "NodeManiplater/JsonNodeManiplater.h"
#include "ReadNode/ReadNode.h"
#include "WriteNode/WriteNode.h"


//ジェーソンファイル名(「.json」省略！！！！)
//ファイル名はすべてAssets/Registryにあるからそこを見るべし
class Miyajison
{
	//ジェーソンファイルのルートを管理している
	class DataLibrary;
	//ファイルが更新されたか追跡する
	class FileObserver;
	//書き込み更新のあったジェーソンファイルをセーブする
	class DataSaver;

public:

	static Miyajison* Get();

	Miyajison(const Miyajison&) = delete;
	Miyajison& operator=(const Miyajison&) = delete;
	Miyajison(Miyajison&&) = delete;
	Miyajison& operator=(Miyajison&&) = delete;

	//nest_で指した階層を読み取り用のハンドルにして返す
	//nest_が空ならファイル全体を指す。存在しない階層だったら、ReadNodeのIsValid()がfalseのを返す
	ReadNode OpenRead(std::string const& fileName_, std::vector<std::string> const& nest_ = {});

	//nest_で指した階層を書き込み用のハンドルにして返す
	//存在しない階層は空のオブジェクトとして作成する
	//途中にオブジェクトではない値があった場合は、データを消さずにWriteNodeのIsValid()がfalseを返す
	WriteNode OpenWrite(std::string const& fileName_, std::vector<std::string> const& nest_ = {});

	//dataSaverがsaveListにため込んだ全てのジェーソンデータをファイルに記録する
	void SaveAll();
	//単発セーブ
	void Save(std::string const& fileName_);
	//該当ファイルがダーティーかどうか
	bool IsDirty(std::string const& fileName_)const;


	//以下読み書きメソッドは古い構造のなごり。少量のデータのケースなどでどうぞ

	///グループ名とキーを入力し目的のデータを引っ張る
	///存在しなかったり型が合わない場合は、デバッグではエラーを通知してDataType{}を返す
	template<typename DataType>
	DataType LoadData(std::string const& fileName_, std::vector<std::string> const& nest_)
	{

#ifdef _DEBUG

		JsonDataChecker::CheckSimply<DataType>(fileName_, nest_);

#endif

		DataType result{};
		
		nlohmann::json const* node = JsonNodeManiplater::FindNode(PullJsonData(fileName_), nest_);

		if (!JsonDataChecker::TryGet(node, result))
		{

#ifdef _DEBUG

			JsonDataChecker::ReportError(JsonDataChecker::ToPathString(fileName_, nest_), node ? "型が合いません" : "存在しません");

#endif
			return DataType{};
		}

		return result;
	}

	///既定値つきバージョン。存在しないときは、エラーにせず黙って既定値を返す
	template<typename DataType>
	DataType LoadData
	(
		std::string const& fileName_,
		std::vector<std::string> const& nest_,
		DataType const& default_
	)
	{
#ifdef _DEBUG

		JsonDataChecker::CheckSimply<DataType>(fileName_, nest_);

#endif

		nlohmann::json const* node = JsonNodeManiplater::FindNode(PullJsonData(fileName_), nest_);

		if (!node) return default_;

		DataType result{};
		if (!JsonDataChecker::TryGet(node, result))
		{

#ifdef _DEBUG

			JsonDataChecker::ReportError(JsonDataChecker::ToPathString(fileName_, nest_), "型が合いません");

#endif
			return default_;
		}

		return result;
	}

	template<typename DataType>
	void WriteData
	(
		std::string const& fileName_,
		std::vector<std::string> const& nest_,
		DataType const& data_
	)
	{

#ifdef _DEBUG

		JsonDataChecker::CheckSimply<DataType>(fileName_, nest_);

#endif
		nlohmann::json* current = &PullJsonData(fileName_);

		for (size_t i = 0; i + 1 < nest_.size(); ++i)
		{
			std::string const& key = nest_[i];

			if (!(*current)[key].is_object())
			{
				(*current)[key] = nlohmann::json::object();
			}
			current = &(*current)[key];
		}

		//最後の階層にデータを書き込む
		(*current)[nest_.back()] = data_;

		//保存リストに追加
		AddToSaveList(fileName_);
		//ダーティフラグを付与
		MarkAsDirty(fileName_);
	}

private:

	Miyajison();

	std::unique_ptr<DataLibrary> jsonDataLibrary;
	std::unique_ptr<FileObserver> fileObserver;
	std::unique_ptr<DataSaver> dataSaver;

	///ファイル名からジェーソンデータをライブラリーから引っ張り、返す
	nlohmann::json& PullJsonData(std::string const& fileName_);

	//パスからジェーソンファイルを読み込んでジェーソンデータを返す
	nlohmann::json LoadJsonFile(std::string const& filePath_);

	//ジェーソンファイルレジストリーから全てのジェーソンファイルのパスを取得して読み込み、
	///ライブラリーに詰めていく
	void LoadAllJsonFiles();

	//ファイルをSave()の対象にする
	void AddToSaveList(std::string const& fileName_);

	//古い読み書きメソッド用。
	void MarkAsDirty(std::string const& fileName_);
};


