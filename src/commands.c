#include "vulkan_app.h"
#include <stdlib.h>

void	create_command_pool(t_app *app)
{
	VkCommandPoolCreateInfo	pool_info;

	pool_info = (VkCommandPoolCreateInfo){0};
	pool_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
	pool_info.queueFamilyIndex = (uint32_t)app->qf.graphics;
	if (vkCreateCommandPool(app->device, &pool_info, NULL,
			&app->command_pool) != VK_SUCCESS)
		ft_exit_error("Echec creation command pool");
}

static void	record_command_buffer(t_app *app, uint32_t index)
{
	VkCommandBufferBeginInfo	begin_info;
	VkRenderPassBeginInfo		pass_info;
	VkClearValue				clear_color;

	begin_info = (VkCommandBufferBeginInfo){0};
	begin_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	vkBeginCommandBuffer(app->command_buffers[index], &begin_info);
	clear_color = (VkClearValue){{{0.0f, 0.0f, 0.0f, 1.0f}}};
	pass_info = (VkRenderPassBeginInfo){0};
	pass_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
	pass_info.renderPass = app->render_pass;
	pass_info.framebuffer = app->swap_chain_framebuffers[index];
	pass_info.renderArea.extent = app->swap_chain_extent;
	pass_info.clearValueCount = 1;
	pass_info.pClearValues = &clear_color;
	vkCmdBeginRenderPass(app->command_buffers[index], &pass_info,
		VK_SUBPASS_CONTENTS_INLINE);
	vkCmdBindPipeline(app->command_buffers[index],
		VK_PIPELINE_BIND_POINT_GRAPHICS, app->graphics_pipeline);
	vkCmdDraw(app->command_buffers[index], 3, 1, 0, 0);
	vkCmdEndRenderPass(app->command_buffers[index]);
	if (vkEndCommandBuffer(app->command_buffers[index]) != VK_SUCCESS)
		ft_exit_error("Echec enregistrement command buffer");
}

void	create_command_buffers(t_app *app)
{
	VkCommandBufferAllocateInfo	alloc_info;
	uint32_t						i;

	app->command_buffers = malloc(sizeof(VkCommandBuffer)
			* app->swap_chain_image_count);
	alloc_info = (VkCommandBufferAllocateInfo){0};
	alloc_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	alloc_info.commandPool = app->command_pool;
	alloc_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	alloc_info.commandBufferCount = app->swap_chain_image_count;
	if (vkAllocateCommandBuffers(app->device, &alloc_info,
			app->command_buffers) != VK_SUCCESS)
		ft_exit_error("Echec allocation command buffers");
	i = 0;
	while (i < app->swap_chain_image_count)
	{
		record_command_buffer(app, i);
		i++;
	}
}
