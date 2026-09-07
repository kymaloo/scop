#include "vulkan_app.h"

static void	submit_draw_commands(t_app *app, uint32_t image_index)
{
	VkSubmitInfo			submit_info;
	VkSemaphore				wait_sem[1];
	VkSemaphore				signal_sem[1];
	VkPipelineStageFlags	wait_stages[1];

	wait_sem[0] = app->image_available_semaphores[app->current_frame];
	signal_sem[0] = app->render_finished_semaphores[app->current_frame];
	wait_stages[0] = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	submit_info = (VkSubmitInfo){0};
	submit_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	submit_info.waitSemaphoreCount = 1;
	submit_info.pWaitSemaphores = wait_sem;
	submit_info.pWaitDstStageMask = wait_stages;
	submit_info.commandBufferCount = 1;
	submit_info.pCommandBuffers = &app->command_buffers[image_index];
	submit_info.signalSemaphoreCount = 1;
	submit_info.pSignalSemaphores = signal_sem;
	if (vkQueueSubmit(app->graphics_queue, 1, &submit_info,
			app->in_flight_fences[app->current_frame]) != VK_SUCCESS)
		ft_exit_error("Echec soumission draw command buffer");
}

static void	present_frame(t_app *app, uint32_t image_index)
{
	VkPresentInfoKHR	present_info;
	VkSemaphore			wait_sem[1];
	VkSwapchainKHR		swap_chains[1];

	wait_sem[0] = app->render_finished_semaphores[app->current_frame];
	swap_chains[0] = app->swap_chain;
	present_info = (VkPresentInfoKHR){0};
	present_info.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
	present_info.waitSemaphoreCount = 1;
	present_info.pWaitSemaphores = wait_sem;
	present_info.swapchainCount = 1;
	present_info.pSwapchains = swap_chains;
	present_info.pImageIndices = &image_index;
	vkQueuePresentKHR(app->present_queue, &present_info);
}

void	draw_frame(t_app *app)
{
	uint32_t	image_index;

	vkWaitForFences(app->device, 1, &app->in_flight_fences[app->current_frame],
		VK_TRUE, UINT64_MAX);
	vkResetFences(app->device, 1, &app->in_flight_fences[app->current_frame]);
	vkAcquireNextImageKHR(app->device, app->swap_chain, UINT64_MAX,
		app->image_available_semaphores[app->current_frame],
		VK_NULL_HANDLE, &image_index);
	submit_draw_commands(app, image_index);
	present_frame(app, image_index);
	app->current_frame = (app->current_frame + 1) % MAX_FRAMES_IN_FLIGHT;
}
