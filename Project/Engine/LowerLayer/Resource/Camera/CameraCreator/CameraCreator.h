#pragma once
#include "../CameraContext.h"
#include "../CameraStructure/CameraBehavior.h"
#include "../CameraStructure/CameraTransform/CameraTransform.h"
#include "../CameraContextRuntime/CameraSocket.h"


struct CameraDesc;
class CameraBehavior;

class CameraContext::CameraCreator
{
public:

	CameraCreator(NexusFieldProof proof_);

	template<CameraSocket::SocketTag dstSocket, typename CameraType>
	std::unique_ptr<CameraType> Create()
	{
		return std::make_unique<CameraType>(CameraBehavior::InstantiateLicence{});
	}
};

