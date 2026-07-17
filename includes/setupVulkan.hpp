#include "scop.hpp"

class setupVulkan
{
	public:
		void run();
		setupVulkan();
		~setupVulkan();

	private:
		void initWindow();
		void initVulkan();
		void mainLoop();
		void cleanup();
		void createInstance();

		bool checkValidationLayerSupport();
		bool isDeviceSuitable(VkPhysicalDevice device);

		const std::vector<const char*> validationLayers = {
			"VK_LAYER_KHRONOS_validation"
		};

		void pickPhysicalDevice();

		GLFWwindow *window;
		VkInstance instance;
};