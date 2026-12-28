#pragma once

//使用目的
enum class BufferUsage
{
	kRead,
	kWrite
};


//ピンポンバッファインターフェース
struct IPingPong
{
	virtual ~IPingPong() = default;

	//内部の役割をスワップさせる
	virtual void Swap() = 0;
	//ステートを同期させる
	virtual void SynchronizeStatus(ProjectConfig::Render::NumBuffer numBuffer_) = 0;
	//バリアを生成仮想関数
	virtual std::optional<D3D12_RESOURCE_BARRIER> CreateBarrier(BufferUsage usage_) = 0;

protected:

	//使用法に応じて、適切にバッファのインデックスを出す
	virtual int ProperBufferIndex(BufferUsage usage_)const = 0;
};

struct IDualRole
{
	virtual ~IDualRole() = default;
	virtual D3D12_RESOURCE_STATES ResourceStateTable(BufferUsage usage_)const = 0;
};

//シェーダーバッファのインターフェース
struct IReadable
{
	virtual ~IReadable() = default;
	virtual SRVHeapIndex OutProperSRVHeapIndex(int index_ = 0)const = 0;
};

//リードオンリーバッファのインターフェース
struct IReadOnly
{
	virtual ~IReadOnly() = default;

	virtual D3D12_RESOURCE_BARRIER CreateBarrierAsReading() = 0;
};

//アップロードするバッファのインターフェース
struct IUpload
{
	virtual ~IUpload() = default;
	virtual D3D12_RESOURCE_BARRIER CreateBarrierAsCopy() = 0;
};

//CPUから書き込み可能
struct IWritableCPU
{
	//片方だけ書き込む。ランタイム用
	template<typename DataType>
	void Write(const UINT index_,const DataType& data_)
	{
		*reinterpret_cast<DataType*>(mappedPtrs[index_]) = data_;
	}

	//配列データバージョン
	template<typename DataType>
	void WriteRange(const UINT frameIndex_, std::vector<DataType> const& data_)
	{
		std::memcpy(mappedPtrs[frameIndex_], data_.data(), sizeof(DataType) * data_.size());
	}

	template<typename DataType>
	void WriteRange(const UINT frameIndex_, std::vector<DataType> const& data_,size_t numCopy_)
	{
		ErrorMessageOutput::Assert::DetectError
		(
			numCopy_ <= data_.size(),
			"sizeOver",
			"BufferInterface.h"
		);
		
		std::memcpy(mappedPtrs[frameIndex_], data_.data(), sizeof(DataType) * numCopy_);
	}

	//データ型が配列なものに対してのインデックスを指定して単一のデータを入れる
	template<typename DataType>
	void WriteElement(const UINT index_, const DataType& data_, UINT const arrIndex_)
	{
		auto* dst = reinterpret_cast<DataType*>(mappedPtrs[index_]);

		dst[arrIndex_] = data_;
	}


	//両方に書き込む。初期化用
	template<typename DataType>
	void WriteInBoth
	(
		const std::array<DataType, (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer>& doubleData_
	)
	{
		Write(0, doubleData_[0]);
		Write(1, doubleData_[1]);
	}

	//配列データバージョン.同じく初期化用
	template<typename DataType>
	void WriteRangeInBoth
	(
		const std::array<std::vector<DataType>, (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer>& doubleData_
	)
	{
		WriteRange(0, doubleData_[0]);
		WriteRange(1, doubleData_[1]);
	}

	virtual ~IWritableCPU() {};

protected:

	//マップ済みポインタ
	std::array<void*, (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer> mappedPtrs;
	//初期化でマッピングする
	void Map(std::array<ID3D12Resource*, (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer> resources_);

};

//ディプスバッファのインターフェース
struct IDepthBuffer:IDualRole
{
	virtual ~IDepthBuffer() = default;

	virtual D3D12_CPU_DESCRIPTOR_HANDLE OutProperDSVHeapHandle()const = 0;
protected:
	virtual D3D12_RESOURCE_STATES ResourceStateTable(BufferUsage usage_)const override;

};

//カラーバッファインターフェース
struct IColorBuffer:IDualRole
{
	virtual ~IColorBuffer() = default;
	virtual D3D12_CPU_DESCRIPTOR_HANDLE OutProperRTVHeapHandle()const = 0;
protected:
	virtual D3D12_RESOURCE_STATES ResourceStateTable(BufferUsage usage_)const override;
};


///+///////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////
///コンピュートバッファ専用のインターフェース
struct IComputeBuffer:IPingPong, IDualRole
{
private:

	//内部ステータス
	enum Status
	{
		kComputeResource_ShaderResource,
		kShaderResource_ComputeResource,
		kSingle
	}status = kComputeResource_ShaderResource;

public:

	virtual ~IComputeBuffer() = default;
	virtual void Swap()override;
	virtual std::optional<D3D12_RESOURCE_BARRIER> CreateBarrier(BufferUsage usage_) = 0;

protected:

	///いつかそのひがきたら
	//virtual uint32_t OutProperUAVHeapIndex()const = 0;
	virtual int ProperBufferIndex(BufferUsage usage_)const override;
	virtual void SynchronizeStatus(ProjectConfig::Render::NumBuffer numBuffer_)override;
	virtual D3D12_RESOURCE_STATES ResourceStateTable(BufferUsage usage_)const override;

};
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////
///カラーバッファやディプスバッファなどのテクスチャに対して書き込みを行うもの
struct IRenderTarget:IPingPong
{
private:

	//内部ステータス
	enum Status
	{
		kRenderTarget_ShaderResource,
		kShaderResource_RenderTarget,
		kSingle
	}status = kSingle;

public:

	virtual ~IRenderTarget() = default;

	//適切なバリアを出す
	virtual std::optional<D3D12_RESOURCE_BARRIER> CreateBarrier(BufferUsage usage_) = 0;
	virtual void Swap()override;
	//ほぼデバッグ用。srvのgpuハンドルを返す
	virtual D3D12_GPU_DESCRIPTOR_HANDLE OutProperSRVHandleGPU(int index_ = 0)const = 0;

protected:

	virtual int ProperBufferIndex(BufferUsage usage_)const override;
	virtual void SynchronizeStatus(ProjectConfig::Render::NumBuffer numBuffer_)override;
};


