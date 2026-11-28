#pragma once

#include <string>
#include <cstdint>
#include <vector>
class RHIFrameBuffer;
class RHIRenderPass;
class RHIPipeline;
class RHIRDGBuilder
{
public:
    enum class PassFlag : std::uint32_t
    {
        Graphics,
        Compute,
        Swapchain
    };
public:
    RHIRDGBuilder();
    virtual ~RHIRDGBuilder();
public:
    virtual void AddPass(std::string PassName, RHIRDGBuilder::PassFlag Flag) = 0;
    virtual void Create() = 0;
private:
    /*
     * 每个Subpass一个Framebuffer
     */
    std::vector<RHIFrameBuffer *> Framebuffers;
    /*
     * 一个Render Pass中有多个Subpass
     */
    RHIRenderPass *RenderPass;
    /*
     * 渲染管线
     */
    std::vector<RHIPipeline *> Pipelines;
};



