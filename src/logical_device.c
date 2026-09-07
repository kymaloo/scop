#include "vulkan_app.h"

static uint32_t	fill_queue_create_infos(t_app *app,
					VkDeviceQueueCreateInfo *infos, float *priority)
{
	uint32_t	count;

	count = 0;
	infos[count] = (VkDeviceQueueCreateInfo){0};
	infos[count].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
	infos[count].queueFamilyIndex = (uint32_t)app->qf.graphics;
	infos[count].queueCount = 1;
	infos[count].pQueuePriorities = priority;
	count++;
	if (app->qf.present != app->qf.graphics)
	{
		infos[count] = (VkDeviceQueueCreateInfo){0};
		infos[count].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
		infos[count].queueFamilyIndex = (uint32_t)app->qf.present;
		infos[count].queueCount = 1;
		infos[count].pQueuePriorities = priority;
		count++;
	}
	return (count);
}

void	create_logical_device(t_app *app)
{
	float						priority;
	VkDeviceQueueCreateInfo	queue_infos[2];
	VkPhysicalDeviceFeatures	features;
	VkDeviceCreateInfo			create_info;
	const char					*extensions[1];

	priority = 1.0f;
	features = (VkPhysicalDeviceFeatures){0};
	extensions[0] = VK_KHR_SWAPCHAIN_EXTENSION_NAME;
	create_info = (VkDeviceCreateInfo){0};
	create_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
	create_info.pQueueCreateInfos = queue_infos;
	create_info.queueCreateInfoCount = fill_queue_create_infos(app,
			queue_infos, &priority);
	create_info.pEnabledFeatures = &features;
	create_info.enabledExtensionCount = 1;
	create_info.ppEnabledExtensionNames = extensions;
	if (vkCreateDevice(app->physical_device, &create_info, NULL,
			&app->device) != VK_SUCCESS)
		ft_exit_error("Echec creation logical device");
	vkGetDeviceQueue(app->device, (uint32_t)app->qf.graphics, 0,
		&app->graphics_queue);
	vkGetDeviceQueue(app->device, (uint32_t)app->qf.present, 0,
		&app->present_queue);
}
