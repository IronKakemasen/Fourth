#include "PreCompileHeader.h"
#include "PathBehavior.h"
#include "../../RenderPass/AllRenderPass/AllPassInclude.h"
#include "../../RenderPass/AllRenderPass/RenderPassTraits.h"



using namespace RenderPassTraits;

RenderContext::PathBehavior::PathBehavior(NexusFieldProof proof_, std::string const& name_)
	:name(name_)
{

}

std::pair<std::string, D3D12_GPU_DESCRIPTOR_HANDLE> RenderContext::PathBehavior::RunPassDebug
(
    BufferContext::BufferDispatcher& bufDispatcher_,
    RenderCmdWrapper& cmdWrapper_
)
{
    std::pair<std::string, D3D12_GPU_DESCRIPTOR_HANDLE> result;

    std::apply
    (
        [&bufDispatcher_,&cmdWrapper_ ,&result](auto*... pass)
        {
            (
                [&]()
                {
                    if (pass == nullptr) return;

                    std::string passName = PassClassTraits<std::remove_pointer_t<decltype(pass)>>::kName;

                    auto handle_index = 
                    static_cast<PassBehavior*>(pass)->Debug
                    (
                        passName,
                        bufDispatcher_,
                        cmdWrapper_
                    );

                    if (handle_index.first.has_value())
                    {
                        if (result.first.empty())
                        {
                            result.first = passName + std::to_string(handle_index.second);
                            result.second = *handle_index.first;
                        }
                    }

                }(),
                ...
            );
        },
        passes
    );

    return result;
}

void RenderContext::PathBehavior::ChangeAllrenderTargetReading
(
    BufferContext::BufferDispatcher& bufDispatcher_,
    RenderCmdWrapper& cmdWrapper_
)
{
    std::apply
    (
        [&bufDispatcher_, &cmdWrapper_](auto*... pass)
        {
            (
                [&]()
                {
                    if (pass == nullptr) return;

                    pass->ChangeOwnedBufferStateReading
                    (
                        bufDispatcher_,
                        cmdWrapper_
                    );

                }(),
                    ...
            );
        },
        passes
    );
}

