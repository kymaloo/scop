#include "vulkan_app.h"
#include <string.h>
#include <stdlib.h>

void	find_queue_families(t_app *app, VkPhysicalDevice dev)
{
	uint32_t					count;
	VkQueueFamilyProperties	*families;
	uint32_t					i;
	VkBool32					present_support;

	app->qf.graphics = -1;
	app->qf.present = -1;
	vkGetPhysicalDeviceQueueFamilyProperties(dev, &count, NULL);
	families = malloc(sizeof(VkQueueFamilyProperties) * count);
	vkGetPhysicalDeviceQueueFamilyProperties(dev, &count, families);
	i = 0;
	while (i < count && (app->qf.graphics == -1 || app->qf.present == -1))
	{
		if (families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
			app->qf.graphics = (int)i;
		present_support = VK_FALSE;
		vkGetPhysicalDeviceSurfaceSupportKHR(dev, i, app->surface,
			&present_support);
		if (present_support)
			app->qf.present = (int)i;
		i++;
	}
	free(families);
}

static int	has_swapchain_extension(VkPhysicalDevice dev)
{
	uint32_t				ext_count;
	VkExtensionProperties	*exts;
	uint32_t				i;
	int						found;

	vkEnumerateDeviceExtensionProperties(dev, NULL, &ext_count, NULL);
	exts = malloc(sizeof(VkExtensionProperties) * ext_count);
	vkEnumerateDeviceExtensionProperties(dev, NULL, &ext_count, exts);
	i = 0;
	found = 0;
	while (i < ext_count && !found)
	{
		if (strcmp(exts[i].extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME) == 0)
			found = 1;
		i++;
	}
	free(exts);
	return (found);
}

int	is_device_suitable(t_app *app, VkPhysicalDevice dev)
{
	find_queue_families(app, dev);
	return (app->qf.graphics != -1 && app->qf.present != -1
		&& has_swapchain_extension(dev));
}
