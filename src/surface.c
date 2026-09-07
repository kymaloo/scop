#include "vulkan_app.h"

void	create_surface(t_app *app)
{
	if (glfwCreateWindowSurface(app->instance, app->window, NULL,
			&app->surface) != VK_SUCCESS)
		ft_exit_error("Echec creation surface");
}
