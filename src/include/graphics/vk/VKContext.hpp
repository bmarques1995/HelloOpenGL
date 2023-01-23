#ifndef VK_CONTEXT_HPP
#define VK_CONTEXT_HPP

#include "interface/GraphicsContext.hpp"
#include <cstdint>
#define GLFW_INCLUDE_VULKAN
#include <glfw/glfw3.h>
#include <vulkan/vulkan.hpp>
#include <functional>
#include <map>
#include <set>

namespace APILearning
{
	struct VKSwapChainSupportDetails
	{
		VkSurfaceCapabilitiesKHR capabilities;
		std::vector<VkSurfaceFormatKHR> formats;
		std::vector<VkPresentModeKHR> presentModes;
	};

	class VKContext : public GraphicsContext
	{
	public:
		VKContext(GLFWwindow* window);
		~VKContext();

		virtual void Update() override;
		virtual void SetClearColor(float r, float g, float b, float a) override;

	private:
		void StartInstance();
		void StartSurface(GLFWwindow* window);
		void StartPhysicalDevice();
		void StartLogicalDevice();
		void StartQueue();
		void StartSwapChain(GLFWwindow* window);
		void StartImageViews();
		void StartRenderPass();
		void StartFramebuffers();
		void StartCommandPool();
		void StartCommandBuffer();
		void StartSyncObjects();

		uint32_t RatePhysicalDevice(VkPhysicalDevice device);
		void SelectPhysicalDevice();
		bool IsDeviceSuitable(VkPhysicalDevice device);
		bool CheckDeviceExtensionSupport(VkPhysicalDevice device);
		VKSwapChainSupportDetails QuerySwapChainSupport(VkPhysicalDevice device);
		VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
		VkPresentModeKHR ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
		VkExtent2D ChooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, GLFWwindow* window);
		void RecordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);
		
		VkInstance m_Instance;
		VkSurfaceKHR m_Surface;
		VkPhysicalDevice m_CurrentDevice;
		VkDevice m_LogicalDevice;
		VkQueue m_GraphicsQueue;
		VkQueue m_PresentQueue;
		
		VkSwapchainKHR m_SwapChain;
		std::vector<VkImage> m_SwapChainImages;
		VkFormat m_SwapChainImageFormat;
		VkExtent2D m_SwapChainExtent;

		VkSemaphore m_AvailableSemaphore;
		VkSemaphore m_FinishedSemaphore;
		VkFence m_Fence;

		std::vector<VkImageView> m_SwapChainImageViews;
		std::vector<VkFramebuffer> m_SwapChainFramebuffers;

		VkRenderPass m_RenderPass;
		VkCommandPool m_CommandPool;
		VkCommandBuffer m_CommandBuffer;

		VkPhysicalDeviceProperties m_DeviceProperties;
		std::multimap<uint32_t,VkPhysicalDevice> m_Devices;

		uint32_t m_GraphicsQueueFamilyIndex;
		uint32_t m_PresentQueueFamilyIndex;
		
#if defined(DEBUG) || defined(_DEBUG)
		VkDebugUtilsMessengerEXT m_Debugger;
		PFN_vkCreateDebugUtilsMessengerEXT m_DebuggerCreator;
		PFN_vkDestroyDebugUtilsMessengerEXT m_DebuggerDestroyer;

		const std::vector<const char*> m_ValidationLayers = {
			"VK_LAYER_KHRONOS_validation"
		};

		VKSwapChainSupportDetails m_SwapChainDetails;
#endif

		const std::vector<const char*> m_DeviceExtensions = {
			VK_KHR_SWAPCHAIN_EXTENSION_NAME
		};

		float m_ClearColor[4];
	};
}

#endif
