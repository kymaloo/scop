#include "vulkan_app.h"
#include <stdio.h>

void	glfw_error_callback(int code, const char *description)
{
	fprintf(stderr, "Erreur GLFW (%d): %s\n", code, description);
}

void	init_window(t_app *app)
{
	glfwSetErrorCallback(glfw_error_callback);
	if (!glfwInit())
		ft_exit_error("Echec glfwInit");
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
	app->window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan Triangle",
			NULL, NULL);
	if (!app->window)
	{
		glfwTerminate();
		ft_exit_error("Echec glfwCreateWindow");
	}
}
