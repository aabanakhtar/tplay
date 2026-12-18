#include <print>
#include <GLFW/glfw3.h>
#include <webgpu/webgpu_cpp.h>


constexpr std::uint32_t wHeight = 512; 
constexpr std::uint32_t wWidth = 512; 


static wgpu::Adapter adapter; 
static wgpu::Device device; 
static wgpu::Surface surf; 
static wgpu::TextureFormat tf; 


void configSurf() { 

}

void initVideo() {
    configSurf(); 
}

void render() {

}

void start() {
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
    // adapter -> a read-only represenation of the gpu 
    wgpu::Future future = inst.RequestAdapter(nullptr, wgpu::CallbackMode::WaitAnyOnly, [](wgpu::RequestAdapterStatus status, wgpu::Adapter a, wgpu::StringView msg) {
        if (status != wgpu::RequestAdapterStatus::Success) { 
            std::println("Request Adapter Error: {0}", msg);
            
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
        std::println("Error {0}: {1}", err_type, err_msg); 
    });

    wgpu::Future f2 = adapter.RequestDevice(&device_descriptor, wgpu::CallbackMode::WaitAnyOnly, [](wgpu::RequestDeviceStatus status, wgpu::Device d, wgpu::StringView msg) {
        if (status != wgpu::RequestDeviceStatus::Success) { 
            std::println("Couldn't create device: {0}", msg); 
            
            // TODO: same as above
            exit(0); 
        }

        device = std::move(d); 
    });

    inst.WaitAny(f2, UINT64_MAX); 

    initVideo();

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        render(); 
        // let the api update
        surf.Present(); 
        inst.ProcessEvents(); 
    }
}


int main() {
    std::println("WGPU Hello!");
    start();

    return 0;
}