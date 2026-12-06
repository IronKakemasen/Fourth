#include "PreCompileHeader.h"
#include "MeshDataBufferCreator.h"
#include "../../../ModelStructure/ModelData/ModelDataFromFile.h"
#include "../../ModelSlotAllocator/ModelDataLibrary/ModelDataLibrary.h"

//外部
#include "../../../../../Buffer/BufferCreateTools/BufferCreator.h"
//ほんとはstaticStructuredBufferDescriptionだけでいいんだけど、文字列制限なのかインクルードできないので
#include "../../../../../Buffer/BufferDefinition/AllBufferDescsInclude.h"

using namespace StructuredBufferModelData;

[[nodiscard]] std::vector<ModelContext::ModelDataCreator::MeshDataBufferUniqueIDGroup> 
ModelContext::ModelDataCreator::MeshDataBufferCreator::CreateMeshDataBuffer
(
    ModelContext::ModelSlotAllocator* allocator_, 
    const std::vector<MeshCPU>& data_,
	BufferContext::BufferCreator* bufferCreator_,
	BufferContext::BufferCollector* bufferCollector_,
	std::string const& modelFileName_,
	MeshDataID& meshDataID_
)
{
    ///メッシュデータのバッファユニークID群のコンテナ
    std::vector<MeshDataBufferUniqueIDGroup> meshDataBufferUniqueIDContainer;

    //バッファディスクを作り、それをもとにバッファを生成してユニークIDを返す
    auto tmpCreateBufferFunc = [bufferCreator_]<typename DataType>(size_t size_, std::string const& meshDataKey_, std::string const& bufferName_)
    {
        std::string bufferName = meshDataKey_ + "<" + bufferName_ + ">";
        StaticStructuredBufferDescription desc(sizeof(DataType), (UINT)size_, 0);

        return bufferCreator_->Create(desc, bufferName);
    };

    //サブメッシュのカウント。バッファの命名に使用
    UINT subMeshCnt{};
    
    //MeshDataBufferUniqueIDGroupコンテナ上の番地を記録するため。(サブメッシュも含む)
    std::vector<MeshDataID> meshDataIDContainer;
    //同様に、メッシュレット数。
    std::vector<size_t> meshletSize;


    ///メッシュデータのGPUバッファを作成
    for (const auto& meshData : data_)
    {
        MeshDataBufferUniqueIDGroup meshDataBufferUniqueID;

        //名前
        std::string meshDataName = modelFileName_ + std::to_string(subMeshCnt);

        //ディスクをもとにバッファを生成
        meshDataBufferUniqueID.verticesGPU        = tmpCreateBufferFunc.operator() < StandardVertexGPU >      
            (meshData.vertices.size(), meshDataName, "Vertices");

        meshDataBufferUniqueID.uniqueVertsIndices = tmpCreateBufferFunc.operator() < UniqueVertexIndexCPUGPU > 
            (meshData.uniqueVertexIndices.size(), meshDataName, "UniqueVertsIndices");

        meshDataBufferUniqueID.meshlets           = tmpCreateBufferFunc.operator() < MeshletCPUGPU >           
            (meshData.meshlets.size(), meshDataName, "Meshlets");

        meshDataBufferUniqueID.primIndices        = tmpCreateBufferFunc.operator() < PrimitiveIndexCPUGPU >   
            (meshData.primitiveIndices.size(), meshDataName, "PrimIndices");

        meshDataBufferUniqueIDContainer.emplace_back(meshDataBufferUniqueID);

        //メッシュデータ番地を格納
        meshDataIDContainer.emplace_back(meshDataID_);
        //メッシュレット数を記録
        meshletSize.emplace_back(meshData.meshlets.size());

        //総メッシュデータ数をインクリメント
        meshDataID_ += MeshDataID(1);
    }

    //モデルのファイル名とメッシュデータIDを紐づける
    auto& ModelDataLibrary = allocator_->AccessModelDataLibrary(ModelContext::ModelSlotAllocator::HandleLicence{});
    ModelDataLibrary.Link(modelFileName_, meshDataIDContainer);
    //メッシュレット数も同様に
    ModelDataLibrary.Link(modelFileName_, meshletSize);

    
    //バッファコレクターに生成したバッファを仕分けしてもらう
    bufferCollector_->Distribute();

    //メッシュデータのバッファユニークID群を返す
    return meshDataBufferUniqueIDContainer;
}
