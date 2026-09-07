#include "vulkan_app.h"
#include <stdlib.h>

void	create_framebuffers(t_app *app)
{
	VkFramebufferCreateInfo	create_info;
	VkImageView					attachments[1];
	uint32_t					i;

	app->swap_chain_framebuffers = malloc(sizeof(VkFramebuffer)
			* app->swap_chain_image_count);
	i = 0;
	while (i < app->swap_chain_image_count)
	{
		attachments[0] = app->swap_chain_image_views[i];
		create_info = (VkFramebufferCreateInfo){0};
		create_info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
		create_info.renderPass = app->render_pass;
		create_info.attachmentCount = 1;
		create_info.pAttachments = attachments;
		create_info.width = app->swap_chain_extent.width;
		create_info.height = app->swap_chain_extent.height;
		create_info.layers = 1;
		if (vkCreateFramebuffer(app->device, &create_info, NULL,
				&app->swap_chain_framebuffers[i]) != VK_SUCCESS)
			ft_exit_error("Echec creation framebuffer");
		i++;
	}
}
