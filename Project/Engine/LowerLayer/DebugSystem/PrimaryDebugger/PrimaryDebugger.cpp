#include "PrimaryDebugger.h"
#include "DebugSystems/DebugLayer/DebugLayer.h"
#include "DebugSystems/PointerValidator/PointerValidator.h"
#include "DebugSystems/LeakChecker/LeakChecker.h"

DebugContext::PrimaryDebugger::PrimaryDebugger(NexusFieldProof proof_)
{
	using namespace ProjectConfig::Debug;

#ifndef NDEBUG

	if (kEnableDebugLayer)
	{
		debugLayer = std::make_unique<DebugLayer>(proof_);
		Logger::ConsoleLog<Logger::kSystemLike>("Enabled DebugLayer");
	}

	if (kEnablePointerValidator) 
	{
		pointerValidator = std::make_unique<PointerValidator>(proof_);
		Logger::ConsoleLog<Logger::kSystemLike>("Enabled PointerValidator");
	}

	if (kEnableLeakChecker)
	{
		leakChecker = std::make_unique<LeakChecker>(proof_);
		Logger::ConsoleLog<Logger::kSystemLike>("Enabled LeakChecker");
	}

#endif // NDEBUG

}

DebugContext::PrimaryDebugger::~PrimaryDebugger()
{

}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
