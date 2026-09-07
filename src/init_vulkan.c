#include "vulkan_app.h"

void	init_vulkan(t_app *app)
{
	create_instance(app);
	setup_debug_messenger(app);
	create_surface(app);
	pick_physical_device(app);
	create_logical_device(app);
	create_swap_chain(app);
	create_image_views(app);
	create_render_pass(app);
	create_graphics_pipeline(app);
	create_framebuffers(app);
	create_command_pool(app);
	create_command_buffers(app);
	create_sync_objects(app);
}
