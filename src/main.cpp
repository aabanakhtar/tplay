#include <print>
#include <GLFW/glfw3.h>
#include <webgpu/webgpu_cpp.h>
#include <webgpu/webgpu_glfw.h>
#include "shader_loader.h"


constexpr std::uint32_t wHeight = 512; 
constexpr std::uint32_t wWidth = 512; 


static wgpu::Adapter adapter; 
static wgpu::Device device; 
static wgpu::Surface surf; 
static wgpu::TextureFormat tf;
static wgpu::RenderPipeline render_pipeline;  
static std::string shaderCode = loadShader("../src/vert.wgsl");

void configSurf() {
    wgpu::SurfaceCapabilities caps; 
    surf.GetCapabilities(adapter, &caps); 
    // get the rendering formats (cause different gpus sometimes do different orders of stuff)
    tf = caps.formats[0];

    wgpu::SurfaceConfiguration config = {
        .device = device, 
        .format = tf, 
        .width = wWidth, 
        .height= wHeight
    };

    surf.Configure(&config);
}

void createRenderPipeline() {
    wgpu::ShaderSourceWGSL shader_src = {{.code = shaderCode.c_str()}};
    wgpu::ShaderModuleDescriptor shader_module_desc = {
        .nextInChain = &shader_src
    }; 
    wgpu::ShaderModule shader_mod = device.CreateShaderModule(&shader_module_desc);

    wgpu::ColorTargetState color_target_state = {
        .format = tf
    };


    wgpu::FragmentState fragment_state = {
        .module = shader_mod, 
        .targetCount = 1, 
        .targets = &color_target_state
    }; 


    wgpu::RenderPipelineDescriptor desc = {
        .vertex = {
            .module = shader_mod
        }, 
        .fragment = &fragment_state
    };


    render_pipeline = device.CreateRenderPipeline(&desc); 
}

void initVideo() {
    configSurf(); 
    createRenderPipeline();
}

void render() {
    wgpu::SurfaceTexture surface_texture; 
    surf.GetCurrentTexture(&surface_texture); 


    wgpu::RenderPassColorAttachment attach { 
        .view = surface_texture.texture.CreateView(), 
        .loadOp = wgpu::LoadOp::Clear, 
        .storeOp = wgpu::StoreOp::Store
    };

    wgpu::RenderPassDescriptor desc = { 
        .colorAttachmentCount = 1, 
        .colorAttachments = &attach
    }; 

    wgpu::CommandEncoder encoder = device.CreateCommandEncoder(); 
    wgpu::RenderPassEncoder pass = encoder.BeginRenderPass(&desc);
    pass.SetPipeline(render_pipeline); 
    pass.Draw(3); 
    pass.End(); 
    wgpu::CommandBuffer commands = encoder.Finish(); 


    device.GetQueue().Submit(1, &commands);

}

void start() {
    bool failstate = false;

    if (!glfwInit()) {
        std::println("Failed to init GLFW!"); 
        return;
    }


    // no client api yet
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); 
    GLFWwindow* window = glfwCreateWindow(wWidth, wHeight, "WGPU Test", nullptr, nullptr); 


    // create web-gpu instance (kinda like api context)
    static const auto timed_wait_any_feature = wgpu::InstanceFeatureName::TimedWaitAny;
    wgpu::InstanceDescriptor instanceDescriptor = {
        .requiredFeatureCount = 1, 
        .requiredFeatures = &timed_wait_any_feature
    };
    wgpu::Instance inst = wgpu::CreateInstance(&instanceDescriptor);
    wgpu::RequestAdapterOptions request_opts = {
        .powerPreference = wgpu::PowerPreference::HighPerformance
    };
    // adapter -> a read-only represenation of the gpu 
    wgpu::Future future = inst.RequestAdapter(&request_opts, wgpu::CallbackMode::WaitAnyOnly, [](wgpu::RequestAdapterStatus status, wgpu::Adapter a, wgpu::StringView msg) {
        if (status != wgpu::RequestAdapterStatus::Success) { 
            std::println("Request Adapter Error: {0}", std::string(msg));
             
            // TODO: create exit state
            exit(0); 
        }

        adapter = std::move(a);
    }); 

    inst.WaitAny(future, UINT64_MAX);
    
    // if anything dumb happens behind the scenes when creating the logical device
    // errors can actually happen in this step, unlike before 
    wgpu::DeviceDescriptor device_descriptor;
    device_descriptor.SetUncapturedErrorCallback([](const wgpu::Device&, wgpu::ErrorType err_type, wgpu::StringView err_msg) {
        //std::println("{} : {}", static_cast<int>(err_type), std::string_view(err_msg));
    });

    wgpu::Future f2 = adapter.RequestDevice(&device_descriptor, wgpu::CallbackMode::WaitAnyOnly, [](wgpu::RequestDeviceStatus status, wgpu::Device d, wgpu::StringView msg) {
        if (status != wgpu::RequestDeviceStatus::Success) { 
            
            // TODO: same as above
            exit(0); 
        }

        device = std::move(d); 
    });

    inst.WaitAny(f2, UINT64_MAX); 

    surf = wgpu::glfw::CreateSurfaceForWindow(inst, window);

    initVideo();

    while (!glfwWindowShouldClose(window)) {
        inst.ProcessEvents(); 
        glfwPollEvents();
        render(); 
        // let the api update
        surf.Present(); 
    }

    device.Destroy();
    surf.Unconfigure();
}


int main() {
    std::println("WGPU Hello!");
    start();

    return 0;
}