#pragma once
#include "RHI/RHIObjects/RenderDependencyGraph/RHIRDGBuilder.h"
#include "VulkanRHI/VulkanObjects/Framebuffer/VulkanFrameBuffer.h"
#include "VulkanRHI/VulkanObjects/RenderPass/VulkanRenderPass.h"
#include <vector>
class VulkanRDGBuilder : public RHIRDGBuilder
{
public:
    VulkanRDGBuilder();
    ~VulkanRDGBuilder();
public:
    virtual void AddPass(std::string PassName, RHIRDGBuilder::PassFlag Flag) override final;
    virtual void Create() override final;
};
