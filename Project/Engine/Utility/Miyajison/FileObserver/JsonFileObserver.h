#pragma once
#include "../Miyajison.h"

class Miyajison::FileObserver
{
public:

	struct MiyajisonProof;

	FileObserver(MiyajisonProof proof_);
	
	//ジェーソンファイルがダーティかどうか返す。そのあとに、
	//該当のフラグのダーティをファルスにする
	bool IsDirty(std::string const& fileName_)const;
	//ダーティフラグを消す
	void Clean(std::string const& fileName_);

	void SetDirtyMap(DataLibrary& lib_);

	//追跡のためにダーティフラグをうえつける
	bool& RefDirtyFlag(std::string const& fileName_);


private:

	//ジェーソンファイルのダーティ追跡用
	std::unordered_map<std::string, bool> dirtyMap;

};


struct Miyajison::FileObserver::MiyajisonProof
{
private:
	friend class Miyajison;
	explicit MiyajisonProof() = default;
};
