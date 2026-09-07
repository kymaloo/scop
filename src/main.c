#include "vulkan_app.h"

int	main(void)
{
	t_app	app;

	init_window(&app);
	init_vulkan(&app);
	main_loop(&app);
	cleanup(&app);
	return (0);
}
