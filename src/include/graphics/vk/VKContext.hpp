#ifndef VK_CONTEXT_HPP
#define VK_CONTEXT_HPP

#include "interface/GraphicsContext.hpp"
#include <cstdint>
#include <vulkan/vulkan.hpp>
#include <functional>

namespace APILearning
{
	class VKContext : public GraphicsContext
	{
	public:
		VKContext();
		~VKContext();

		virtual void Update() override;
		virtual void SetClearColor(float r, float g, float b, float a) override;

	private:
		void StartInstance();
		void setupDebugMessenger();

		void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);
		std::vector<const char*> getRequiredExtensions();
		bool checkValidationLayerSupport();

		VkInstance m_Instance;
		VkDebugUtilsMessengerEXT m_Debugger;
		PFN_vkCreateDebugUtilsMessengerEXT m_DebuggerCreator;

		const std::vector<const char*> validationLayers = {
			"VK_LAYER_KHRONOS_validation"
		};

#ifdef NDEBUG
		const bool enableValidationLayers = false;
#else
		const bool enableValidationLayers = true;
#endif

		float m_ClearColor[4];
	};
}

#endif
