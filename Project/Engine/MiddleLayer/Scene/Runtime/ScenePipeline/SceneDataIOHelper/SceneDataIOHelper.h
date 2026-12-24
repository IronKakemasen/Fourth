#pragma once
#include "../ScenePipeline.h"


class SceneContext::ScenePipeline::SceneDataIOHelper
{
public:
	
	SceneDataIOHelper(NexusFieldProof proof_);

	//シーンのインターフェスに組み込むメソッド群
	//シーン名とサブフォルダとファイル名をくっつけてキーにし、返す
	std::string GetJsonFileName(std::vector<std::string> const& subFolders_, std::string const& fileName_)const;
	ReadNode OpenReadNode(std::string const& jsonName_,std::vector<std::string> const& nest_)const;
	WriteNode OpenWriteNode(std::string const& jsonName_, std::vector<std::string> const& nest_)const;
	void Save(std::string const& jsonName_)const;
	void SaveButton(std::string const& jsonName_)const;

	//対象シーンの全てのダーティーなジェーソンファイルを問答無用で保存する
	void SaveScene(std::string const& sceneName_)const;

	//稼働中のシーン名に合わせる
	void ChangeSceneName(std::string const& curSceneName_);
	//シーン名を記録する
	void RegisterSceneName(std::string const& sceneName_);
	//ジェーソンファイルのレジストリーから、全てのシーンのジェーソンファイル名を取得する
	void InputAllSceneJsonFileNames();
	std::map<std::string, std::vector<std::string>> const& WatchAllSceneJsonNames() const;

private:

	//ジェーソンファイルを指定するときにシーン名が必要になるので
	std::string curSceneName{};

	//全シーンのJsonファイル名を所持しておく
	//セーブせずに閉じようとしたときに忠告をするため
	//シーン名＿ジェーソンファイル名
	std::map<std::string, std::vector<std::string>> allSceneJsonNames;

};

