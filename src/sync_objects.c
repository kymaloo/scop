#include "vulkan_app.h"

void	create_sync_objects(t_app *app)
{
	VkSemaphoreCreateInfo	semaphore_info;
	VkFenceCreateInfo		fence_info;
	int						i;

	semaphore_info = (VkSemaphoreCreateInfo){0};
	semaphore_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
	fence_info = (VkFenceCreateInfo){0};
	fence_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
	fence_info.flags = VK_FENCE_CREATE_SIGNALED_BIT;
	i = 0;
	while (i < MAX_FRAMES_IN_FLIGHT)
	{
		if (vkCreateSemaphore(app->device, &semaphore_info, NULL,
				&app->image_available_semaphores[i]) != VK_SUCCESS
			|| vkCreateSemaphore(app->device, &semaphore_info, NULL,
				&app->render_finished_semaphores[i]) != VK_SUCCESS
			|| vkCreateFence(app->device, &fence_info, NULL,
				&app->in_flight_fences[i]) != VK_SUCCESS)
			ft_exit_error("Echec creation objets de synchronisation");
		i++;
	}
}
