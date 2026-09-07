#include "vulkan_app.h"
#include <stdlib.h>

static VkSurfaceFormatKHR	choose_swap_surface_format(t_app *app)
{
	uint32_t			count;
	VkSurfaceFormatKHR	*formats;
	VkSurfaceFormatKHR	chosen;
	uint32_t			i;

	vkGetPhysicalDeviceSurfaceFormatsKHR(app->physical_device, app->surface,
		&count, NULL);
	formats = malloc(sizeof(VkSurfaceFormatKHR) * count);
	vkGetPhysicalDeviceSurfaceFormatsKHR(app->physical_device, app->surface,
		&count, formats);
	chosen = formats[0];
	i = 0;
	while (i < count)
	{
		if (formats[i].format == VK_FORMAT_B8G8R8A8_SRGB
			&& formats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
			chosen = formats[i];
		i++;
	}
	free(formats);
	return (chosen);
}

static VkExtent2D	choose_swap_extent(VkSurfaceCapabilitiesKHR *caps)
{
	VkExtent2D	extent;

	if (caps->currentExtent.width != UINT32_MAX)
		return (caps->currentExtent);
	extent.width = WIDTH;
	extent.height = HEIGHT;
	return (extent);
}

static uint32_t	get_image_count(VkSurfaceCapabilitiesKHR *caps)
{
	uint32_t	count;

	count = caps->minImageCount + 1;
	if (caps->maxImageCount > 0 && count > caps->maxImageCount)
		count = caps->maxImageCount;
	return (count);
}

static void	fill_swapchain_create_info(t_app *app,
				VkSwapchainCreateInfoKHR *create_info,
				VkSurfaceFormatKHR format, VkSurfaceCapabilitiesKHR *caps)
{
	uint32_t	indices[2];

	create_info->sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
	create_info->surface = app->surface;
	create_info->minImageCount = get_image_count(caps);
	create_info->imageFormat = format.format;
	create_info->imageColorSpace = format.colorSpace;
	create_info->imageExtent = choose_swap_extent(caps);
	create_info->imageArrayLayers = 1;
	create_info->imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
	indices[0] = (uint32_t)app->qf.graphics;
	indices[1] = (uint32_t)app->qf.present;
	if (app->qf.graphics != app->qf.present)
	{
		create_info->imageSharingMode = VK_SHARING_MODE_CONCURRENT;
		create_info->queueFamilyIndexCount = 2;
		create_info->pQueueFamilyIndices = indices;
	}
	else
		create_info->imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
	create_info->preTransform = caps->currentTransform;
	create_info->compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
	create_info->presentMode = VK_PRESENT_MODE_FIFO_KHR;
	create_info->clipped = VK_TRUE;
}

void	create_swap_chain(t_app *app)
{
	VkSurfaceCapabilitiesKHR	caps;
	VkSurfaceFormatKHR			format;
	VkSwapchainCreateInfoKHR	create_info;

	vkGetPhysicalDeviceSurfaceCapabilitiesKHR(app->physical_device,
		app->surface, &caps);
	format = choose_swap_surface_format(app);
	create_info = (VkSwapchainCreateInfoKHR){0};
	fill_swapchain_create_info(app, &create_info, format, &caps);
	if (vkCreateSwapchainKHR(app->device, &create_info, NULL,
			&app->swap_chain) != VK_SUCCESS)
		ft_exit_error("Echec creation swapchain");
	vkGetSwapchainImagesKHR(app->device, app->swap_chain,
		&app->swap_chain_image_count, NULL);
	app->swap_chain_images = malloc(sizeof(VkImage)
			* app->swap_chain_image_count);
	vkGetSwapchainImagesKHR(app->device, app->swap_chain,
		&app->swap_chain_image_count, app->swap_chain_images);
	app->swap_chain_image_format = format.format;
	app->swap_chain_extent = create_info.imageExtent;
}
