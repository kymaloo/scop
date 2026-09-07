#include "vulkan_app.h"
#include <stdlib.h>

void	pick_physical_device(t_app *app)
{
	uint32_t			count;
	VkPhysicalDevice	*devices;
	uint32_t			i;

	vkEnumeratePhysicalDevices(app->instance, &count, NULL);
	if (count == 0)
		ft_exit_error("Aucun GPU Vulkan trouve");
	devices = malloc(sizeof(VkPhysicalDevice) * count);
	vkEnumeratePhysicalDevices(app->instance, &count, devices);
	app->physical_device = VK_NULL_HANDLE;
	i = 0;
	while (i < count && app->physical_device == VK_NULL_HANDLE)
	{
		if (is_device_suitable(app, devices[i]))
			app->physical_device = devices[i];
		i++;
	}
	free(devices);
	if (app->physical_device == VK_NULL_HANDLE)
		ft_exit_error("Aucun GPU adapte");
	find_queue_families(app, app->physical_device);
}
