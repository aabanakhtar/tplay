#include <print>
#include <GLFW/glfw3.h>
#include <webgpu/webgpu_cpp.h>


constexpr std::uint32_t wHeight = 512; 
constexpr std::uint32_t wWidth = 512; 


static wgpu::Adapter adapter ; 
static wgpu::Device device; 

void start() {
    if (!glfwInit()) {
        std::println("Failed to init GLFW!"); 
        return;
    }


    // no client api yet
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); 
    GLFWwindow* window = glfwCreateWindow(wWidth, wHeight, "WGPU Test", nullptr, nullptr); 


    // create web-gpu instance
    static const auto timed_wait_any_feature = wgpu::InstanceFeatureName::TimedWaitAny;
    wgpu::InstanceDescriptor instanceDescriptor = {
        .requiredFeatureCount = 1, 
        .requiredFeatures = &timed_wait_any_feature
    };
    wgpu::Instance inst = wgpu::CreateInstance(&instanceDescriptor);
    

    wgpu::Future future = inst.RequestAdapter(nullptr, wgpu::CallbackMode::WaitAnyOnly, [](wgpu::RequestAdapterStatus status, wgpu::Adapter a, wgpu::StringView msg) {
        if (status != wgpu::RequestAdapterStatus::Success) { 
            std::println("Request Adapter Error: {0}", msg);
            
            // TODO: create exit state
            exit(0); 
        }

        adapter = std::move(a);
    }); 

    inst.WaitAny(future, UINT64_MAX);
    
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents(); 
    }
}


int main() {
    std::println("WGPU Hello!");
    start();

    return 0;
}