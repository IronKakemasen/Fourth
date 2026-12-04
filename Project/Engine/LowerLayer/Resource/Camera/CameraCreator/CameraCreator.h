#pragma once
#include "../CameraContext.h"
#include "../CameraStructure/CameraBehavior.h"
#include "../CameraStructure/CameraTransform/CameraTransform.h"


struct CameraDesc;
class CameraBehavior;

class CameraContext::CameraCreator
{
public:

	CameraCreator(NexusFieldProof proof_);

	template<typename CameraType>
	std::unique_ptr<CameraType> Create()
	{

		return std::make_unique<CameraType>(CameraBehavior::InstantiateLicence{});
	}
};

