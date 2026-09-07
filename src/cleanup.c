#include "vulkan_app.h"
#include <stdlib.h>

void	destroy_debug_messenger(t_app *app)
{
	PFN_vkDestroyDebugUtilsMessengerEXT	func;

	if (!ENABLE_VALIDATION_LAYERS)
		return ;
	func = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(
			app->instance, "vkDestroyDebugUtilsMessengerEXT");
	if (func)
		func(app->instance, app->debug_messenger, NULL);
}

static void	destroy_sync_objects(t_app *app)
{
	int	i;

	i = 0;
	while (i < MAX_FRAMES_IN_FLIGHT)
	{
		vkDestroySemaphore(app->device, app->render_finished_semaphores[i],
			NULL);
		vkDestroySemaphore(app->device, app->image_available_semaphores[i],
			NULL);
		vkDestroyFence(app->device, app->in_flight_fences[i], NULL);
		i++;
	}
}

static void	destroy_swap_chain_resources(t_app *app)
{
	uint32_t	i;

	i = 0;
	while (i < app->swap_chain_image_count)
	{
		vkDestroyFramebuffer(app->device, app->swap_chain_framebuffers[i],
			NULL);
		vkDestroyImageView(app->device, app->swap_chain_image_views[i],
			NULL);
		i++;
	}
	vkDestroySwapchainKHR(app->device, app->swap_chain, NULL);
}

void	cleanup(t_app *app)
{
	destroy_sync_objects(app);
	vkDestroyCommandPool(app->device, app->command_pool, NULL);
	destroy_swap_chain_resources(app);
	vkDestroyPipeline(app->device, app->graphics_pipeline, NULL);
	vkDestroyPipelineLayout(app->device, app->pipeline_layout, NULL);
	vkDestroyRenderPass(app->device, app->render_pass, NULL);
	vkDestroyDevice(app->device, NULL);
	vkDestroySurfaceKHR(app->instance, app->surface, NULL);
	destroy_debug_messenger(app);
	vkDestroyInstance(app->instance, NULL);
	glfwDestroyWindow(app->window);
	glfwTerminate();
	free(app->swap_chain_images);
	free(app->swap_chain_image_views);
	free(app->swap_chain_framebuffers);
	free(app->command_buffers);
}
