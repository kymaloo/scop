#ifndef VULKAN_APP_H
# define VULKAN_APP_H

# define GLFW_INCLUDE_VULKAN
# include <GLFW/glfw3.h>
# include <stdint.h>
# include <stddef.h>

# define WIDTH 800
# define HEIGHT 600
# define MAX_FRAMES_IN_FLIGHT 2

# ifdef NDEBUG
#  define ENABLE_VALIDATION_LAYERS 0
# else
#  define ENABLE_VALIDATION_LAYERS 1
# endif

typedef struct s_queue_family
{
	int					graphics;
	int					present;
}						t_queue_family;

typedef struct s_app
{
	GLFWwindow				*window;
	VkInstance				instance;
	VkDebugUtilsMessengerEXT	debug_messenger;
	VkSurfaceKHR			surface;
	VkPhysicalDevice		physical_device;
	VkDevice				device;
	VkQueue					graphics_queue;
	VkQueue					present_queue;
	t_queue_family			qf;
	VkSwapchainKHR			swap_chain;
	VkImage					*swap_chain_images;
	uint32_t				swap_chain_image_count;
	VkFormat				swap_chain_image_format;
	VkExtent2D				swap_chain_extent;
	VkImageView				*swap_chain_image_views;
	VkRenderPass			render_pass;
	VkPipelineLayout		pipeline_layout;
	VkPipeline				graphics_pipeline;
	VkFramebuffer			*swap_chain_framebuffers;
	VkCommandPool			command_pool;
	VkCommandBuffer			*command_buffers;
	VkSemaphore				image_available_semaphores[MAX_FRAMES_IN_FLIGHT];
	VkSemaphore				render_finished_semaphores[MAX_FRAMES_IN_FLIGHT];
	VkFence					in_flight_fences[MAX_FRAMES_IN_FLIGHT];
	uint32_t				current_frame;
}							t_app;

typedef struct s_pipeline_info
{
	VkPipelineShaderStageCreateInfo		stages[2];
	VkPipelineVertexInputStateCreateInfo	vertex_input;
	VkPipelineInputAssemblyStateCreateInfo	input_assembly;
	VkViewport								viewport;
	VkRect2D								scissor;
	VkPipelineViewportStateCreateInfo		viewport_state;
	VkPipelineRasterizationStateCreateInfo	rasterizer;
	VkPipelineMultisampleStateCreateInfo	multisampling;
	VkPipelineColorBlendAttachmentState	color_blend_attachment;
	VkPipelineColorBlendStateCreateInfo	color_blending;
}							t_pipeline_info;

/* utils.c */
char			*read_file(const char *filename, size_t *out_size);
void			ft_exit_error(const char *msg);

/* window.c */
void			glfw_error_callback(int code, const char *description);
void			init_window(t_app *app);

/* debug.c */
void			populate_debug_messenger_create_info(
					VkDebugUtilsMessengerCreateInfoEXT *create_info);
void			setup_debug_messenger(t_app *app);
void			destroy_debug_messenger(t_app *app);

/* instance.c */
int				check_validation_layer_support(void);
void			create_instance(t_app *app);

/* surface.c */
void			create_surface(t_app *app);

/* queue_family.c */
void			find_queue_families(t_app *app, VkPhysicalDevice dev);
int				is_device_suitable(t_app *app, VkPhysicalDevice dev);

/* physical_device.c */
void			pick_physical_device(t_app *app);

/* logical_device.c */
void			create_logical_device(t_app *app);

/* swapchain.c */
void			create_swap_chain(t_app *app);

/* image_views.c */
void			create_image_views(t_app *app);

/* render_pass.c */
void			create_render_pass(t_app *app);

/* pipeline_stages.c */
VkShaderModule	create_shader_module(t_app *app, char *code, size_t size);
void			set_shader_stages(t_pipeline_info *pi, VkShaderModule vert,
					VkShaderModule frag);
void			set_vertex_input_state(t_pipeline_info *pi);
void			set_input_assembly_state(t_pipeline_info *pi);
void			set_viewport_state(t_app *app, t_pipeline_info *pi);

/* pipeline_build.c */
void			create_pipeline_layout(t_app *app);
void			set_pipeline_fixed_states(t_app *app, t_pipeline_info *pi);

/* pipeline_finish.c */
void			create_graphics_pipeline(t_app *app);

/* framebuffers.c */
void			create_framebuffers(t_app *app);

/* commands.c */
void			create_command_pool(t_app *app);
void			create_command_buffers(t_app *app);

/* sync_objects.c */
void			create_sync_objects(t_app *app);

/* init_vulkan.c */
void			init_vulkan(t_app *app);

/* draw_frame.c */
void			draw_frame(t_app *app);

/* main_loop.c */
void			main_loop(t_app *app);

/* cleanup.c */
void			cleanup(t_app *app);

#endif
