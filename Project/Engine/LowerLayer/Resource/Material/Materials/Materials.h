#pragma once


//外部
#include "../../../../../Assets/Shared/Material.h"

class MaterialContext;
class Model;
class ModelContext;
class RenderContext;

class Materials
{
public:

    //ランタイムでバッチングするかどうか
    enum class UpdateType
    {
        kStatic,    //しない
        kDynamic,   //する
        kCount
    };
    
    //これを呼び出したらマテリアルのダーティーをオンにします
    template<Material::Type type>
    auto* GetPtr()
    {
        //データ型チェック  
        Material::CheckIsMaterialTypeAttachable<type>();
        
        auto* paramPtr = GetMaterialPtr<type>();
        //ダーティカウントリセット
        if (paramPtr) dirtyArr[UINT(type)] = (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer;
      
        return paramPtr;
    }
private:

    //インターフェースを絞るため
    friend class MaterialContext;
    friend class Model;
    friend class ModelContext;
    friend class RenderContext;
    
    //IDはMaterialIndexDispatcherが割り当てる
    Materials(UINT materialID_);
    
    //ImGuiで持っているマテリアルのパラメーターのデバッグ用
    void Debug();
    
    //マテリアルタイプごとのデバッグ表示
    template<Material::Type type>
    
    void DebugParams();
    
    //マテリアルタイプからマテリアルの実データを取り出す
    //ヌルの可能性はある
    template<Material::Type type>
    auto* GetMaterialPtr()
    {
        return
            std::get<std::unique_ptr<typename Material::MaterialTypeTraits<type>::dataType>>(params).get();
    }
    
    template<Material::Type type>
    auto* GetMaterialConstPtr()const
    {
        return
            std::get<std::unique_ptr<typename Material::MaterialTypeTraits<type>::dataType>>(params).get();
    }
    
    //マテリアルダーティチェックして、ダーティーだったらそのマテリアルのポインタを返す
    //ほぼバッチング専用
    template<Material::Type type>
    auto* GetMaterialPtrIfDirty()const
    {
        auto* dstMaterial = GetMaterialConstPtr<type>();
        if (dirtyArr[(UINT)type] == 0)
        {
            dstMaterial = nullptr;
       
        }
        return dstMaterial;
    }
    
    //ダーティカウントを一つ減らす
    template<Material::Type type>
    void DecrementDirtyCnt()
    {
#ifdef _DEBUG

        auto& dst = dirtyArr[(UINT)type];
        ErrorMessageOutput::Assert::DetectError
        (
            dst > 0 && dst <= (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer,
            "マテリアルのダーティのインデックスがおかしい",
            "Materials.h"
        );
        dst--;
#else

        dirtyArr[(UINT)type]--;

#endif // _DEBUG
    }

    auto const& WatchMaterialID()const { return materialID; }
    
    //マテリアル配列インデックス群配列のID
    UINT materialID = kInvalid;
    
    //パラメーター群
    Material::MaterialUniqueTuple params;
    
    //バッファ書き込みダーティ判定用
    std::array<UINT, Material::kNumParamExists> dirtyArr;
};


template<>
void Materials::DebugParams<Material::Type::kStandard>();
template<>
void Materials::DebugParams<Material::Type::kGridLine>();
template<>
void Materials::DebugParams<Material::Type::kTransparent>();
