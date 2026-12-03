#pragma once

//厳密にいうと、バッファに書き込むカメラの接続口
//実際に更新・バッチングする必要のあるカメラはこのソケットに接続しているカメラのみということになる
//追加したら、CameraContext::FrontlineSystems::Connectの明示的実体化も
namespace CameraSocket
{
	//ソケットのタグ
	enum class SocketTag
	{
		//デバッグカメラ
		kDebug,




		//この数分のカメラのバッファを作成する必要がある
		kCount
	};

	inline std::string const& SocketName(SocketTag tag_)
	{
#ifdef _DEBUG

		ErrorMessageOutput::Assert::DetectError
		(
			tag_ == SocketTag::kCount,
			"SocketName()でkCountを指定しないでくれ",
			"CameraSocket.h"
		);

#endif // _DEBUG

		static std::string nameTable[(UINT)SocketTag::kCount]
		{
			"Debug"
		};

		return nameTable[UINT(tag_)];
	}


}


