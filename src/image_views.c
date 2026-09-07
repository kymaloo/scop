#include "vulkan_app.h"
#include <stdlib.h>

static void	fill_image_view_create_info(t_app *app,
				VkImageViewCreateInfo *create_info, uint32_t index)
{
	create_info->sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	create_info->image = app->swap_chain_images[index];
	create_info->viewType = VK_IMAGE_VIEW_TYPE_2D;
	create_info->format = app->swap_chain_image_format;
	create_info->components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
	create_info->components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
	create_info->components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
	create_info->components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
	create_info->subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	create_info->subresourceRange.baseMipLevel = 0;
	create_info->subresourceRange.levelCount = 1;
	create_info->subresourceRange.baseArrayLayer = 0;
	create_info->subresourceRange.layerCount = 1;
}

void	create_image_views(t_app *app)
{
	VkImageViewCreateInfo	create_info;
	uint32_t				i;

	app->swap_chain_image_views = malloc(sizeof(VkImageView)
			* app->swap_chain_image_count);
	i = 0;
	while (i < app->swap_chain_image_count)
	{
		create_info = (VkImageViewCreateInfo){0};
		fill_image_view_create_info(app, &create_info, i);
		if (vkCreateImageView(app->device, &create_info, NULL,
				&app->swap_chain_image_views[i]) != VK_SUCCESS)
			ft_exit_error("Echec creation image view");
		i++;
	}
}
