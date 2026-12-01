#ifndef RENDERER_HPP
#define RENDERER_HPP

#define VK_USE_PLATFORM_WIN32_KHR
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <vector>
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <cstring>
#include <stdexcept>
#include <cstdlib>
#include <iostream>
#include <cassert>
#include <array>
#include <vulkan/vk_enum_string_helper.h>
#include <slang.h>
#include <slang-com-ptr.h>
#include "slang-com-helper.h"
#include <cmath>

//#include "vertex.hpp"
#include "shader.hpp"
#include "texture.hpp"
#include "loader.hpp"

constexpr uint32_t maxFramesInFlight{2};

class Renderer
{
	public:
		void run();

		void setWitdthHeight(uint32_t width, uint32_t height);

		void setMainArguments(uint32_t argc, char **argv);
	
	private:
		std::string execLoc;
		GLFWwindow* window;
		uint32_t width { 800 };
		uint32_t height { 600 };
		VkInstance instance;
		VkDebugUtilsMessengerEXT debugMessenger;
		uint32_t argc;
		char **argv;
		VkPhysicalDevice physicalDevice { VK_NULL_HANDLE };
		VkDevice device { VK_NULL_HANDLE };
		VkQueue graphicsQueue;
		VkSurfaceCapabilitiesKHR surfaceCaps;
		VkSurfaceKHR surface { VK_NULL_HANDLE };
		double lastTime { 0 };

		std::array<VkCommandBuffer, maxFramesInFlight> commandBuffers;
		std::array<VkFence, maxFramesInFlight> fences;
		std::array<VkSemaphore, maxFramesInFlight> imageAcquiredSemaphores;
		std::vector<VkSemaphore> renderCompleteSemaphores;

		VkSwapchainKHR swapchain;
		VkSwapchainCreateInfoKHR swapchainCI;
		uint32_t imageCount { 0 };
		uint32_t imageIndex{ 0 };
		uint32_t frameIndex{ 0 };
		std::vector<VkImage> swapchainImages;
		std::vector<VkImageView> swapchainImagesView;
		VkImage depthImage;
		VkImageView depthImageView;
		VkFormat depthFormat { VK_FORMAT_UNDEFINED };
		VkImage normalImage;
		VkImageView normalImageView;
		VkFormat normalFormat { VK_FORMAT_UNDEFINED };
		bool updateSwapchain;

		VkCommandPool commandPool;

		VkImage textureImage;
		VkImageView textureImageView;
		std::vector<VkDescriptorImageInfo> textureDescriptors{};
		VkDescriptorPool descriptorPool{ VK_NULL_HANDLE };
		VkDescriptorSetLayout descriptorSetLayoutTex{ VK_NULL_HANDLE };
		VkDescriptorSet descriptorSetTex{ VK_NULL_HANDLE };

		VkShaderModule shaderModule{};
		ShaderData shaderData{};

		VkPipelineLayout pipelineLayout;
		VkPipeline pipeline;

		glm::vec3 camPos{ 0.0f, 0.0f, -6.0f };
		glm::vec3 objectRotations[3]{};
		glm::ivec2 windowSize{};

		VkDeviceSize vBufSize;
		VkDeviceSize iBufSize;

		//Memory variables to be changed later
		VkDeviceMemory depthImageMemory;
		VkDeviceMemory normalImageMemory;
		VkBuffer vBuffer;
		VkDeviceMemory vertexMemory;
		std::array<ShaderDataBuffer, maxFramesInFlight> shaderDataBuffers;
		VkDeviceMemory textureImageMemory;
		std::array<Texture, 3> textures{};

		void initWindow();
		void initVulkan();
		void mainLoop();
		void cleanup();
		void CreateInstance();
		void PickPhysicalDevice();
		uint32_t PickQueueFamily(VkPhysicalDevice device);
		void CreateLogicalDevice();
		void CreateSurface();
		void CreateSwapchain();
		void CreateDepthImage();
		void CreateNormalImage();
		void LoadMesh();
		void CreateShaderBuffer();
		void SetupSynchronisation();
		void CreateCommandBuffers();
		void LoadTextures();
		void LoadShader();
		void CreateGraphicsPipeline();
		void DrawFrame();
		void UpdateSwapchain();
		static void WindowSizeCallback(GLFWwindow* window, int width, int height);
		inline void CheckSwapchain(VkResult result);
		void CleanupTextures();
		void CleanupSynchronisation();
		void CleanupShaderDataBuffer();
		void CleanupSwapchain();
		void CreateBuffer(VkDeviceSize size, VkBufferUsageFlagBits usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory);
		VkResult CreateImage(VkImage& image, VkDeviceMemory& memory, VkImageCreateInfo& imageCI, VkMemoryPropertyFlags properties);
		uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);
		void SetupDebugMessenger();
		bool CheckValidationLayerSupport();
		std::vector<const char*> GetRequiredExtensions();
		static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback
		(
    		VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
    		VkDebugUtilsMessageTypeFlagsEXT messageType,
    		const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
    		void* pUserData);
		void PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);
};

#endif
