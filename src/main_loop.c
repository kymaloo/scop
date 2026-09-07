#include "vulkan_app.h"

void	main_loop(t_app *app)
{
	while (!glfwWindowShouldClose(app->window))
	{
		glfwPollEvents();
		draw_frame(app);
	}
	vkDeviceWaitIdle(app->device);
}
