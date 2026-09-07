#include "vulkan_app.h"
#include <string.h>
#include <stdlib.h>

static const char	*g_validation_layers[1] = {"VK_LAYER_KHRONOS_validation"};

int	check_validation_layer_support(void)
{
	uint32_t			layer_count;
	VkLayerProperties	*available;
	uint32_t			i;
	int					found;

	vkEnumerateInstanceLayerProperties(&layer_count, NULL);
	available = malloc(sizeof(VkLayerProperties) * layer_count);
	vkEnumerateInstanceLayerProperties(&layer_count, available);
	i = 0;
	found = 0;
	while (i < layer_count && !found)
	{
		if (strcmp(g_validation_layers[0], available[i].layerName) == 0)
			found = 1;
		i++;
	}
	free(available);
	return (found);
}

static const char	**get_required_extensions(uint32_t *count)
{
	const char	**glfw_ext;
	uint32_t	glfw_count;
	const char	**extensions;

	glfw_ext = glfwGetRequiredInstanceExtensions(&glfw_count);
	*count = glfw_count + ENABLE_VALIDATION_LAYERS;
	extensions = malloc(sizeof(char *) * (*count));
	memcpy(extensions, glfw_ext, sizeof(char *) * glfw_count);
	if (ENABLE_VALIDATION_LAYERS)
		extensions[glfw_count] = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;
	return (extensions);
}

static void	fill_app_info(VkApplicationInfo *app_info)
{
	app_info->sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	app_info->pApplicationName = "Triangle";
	app_info->applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	app_info->pEngineName = "No Engine";
	app_info->engineVersion = VK_MAKE_VERSION(1, 0, 0);
	app_info->apiVersion = VK_API_VERSION_1_0;
}

static void	fill_instance_create_info(VkInstanceCreateInfo *create_info,
				VkDebugUtilsMessengerCreateInfoEXT *debug_info)
{
	if (!ENABLE_VALIDATION_LAYERS)
		return ;
	create_info->enabledLayerCount = 1;
	create_info->ppEnabledLayerNames = g_validation_layers;
	populate_debug_messenger_create_info(debug_info);
	create_info->pNext = debug_info;
}

void	create_instance(t_app *app)
{
	VkApplicationInfo					app_info;
	VkInstanceCreateInfo				create_info;
	VkDebugUtilsMessengerCreateInfoEXT	debug_info;
	const char							**extensions;
	uint32_t							ext_count;

	if (ENABLE_VALIDATION_LAYERS && !check_validation_layer_support())
		ft_exit_error("Validation layers demandees mais indisponibles");
	fill_app_info(&app_info);
	extensions = get_required_extensions(&ext_count);
	create_info = (VkInstanceCreateInfo){0};
	create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	create_info.pApplicationInfo = &app_info;
	create_info.enabledExtensionCount = ext_count;
	create_info.ppEnabledExtensionNames = extensions;
	fill_instance_create_info(&create_info, &debug_info);
	if (vkCreateInstance(&create_info, NULL, &app->instance) != VK_SUCCESS)
		ft_exit_error("Echec creation instance Vulkan");
	free(extensions);
}
