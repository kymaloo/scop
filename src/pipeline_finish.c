#include "vulkan_app.h"
#include <stdlib.h>

static void	load_shader_modules(t_app *app, VkShaderModule *vert,
				VkShaderModule *frag)
{
	size_t	vert_size;
	size_t	frag_size;
	char	*vert_code;
	char	*frag_code;

	vert_code = read_file("shaders/vert.spv", &vert_size);
	frag_code = read_file("shaders/frag.spv", &frag_size);
	*vert = create_shader_module(app, vert_code, vert_size);
	*frag = create_shader_module(app, frag_code, frag_size);
	free(vert_code);
	free(frag_code);
}

static void	fill_graphics_pipeline_info(t_app *app, t_pipeline_info *pi,
				VkGraphicsPipelineCreateInfo *pipeline_info)
{
	pipeline_info->sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
	pipeline_info->stageCount = 2;
	pipeline_info->pStages = pi->stages;
	pipeline_info->pVertexInputState = &pi->vertex_input;
	pipeline_info->pInputAssemblyState = &pi->input_assembly;
	pipeline_info->pViewportState = &pi->viewport_state;
	pipeline_info->pRasterizationState = &pi->rasterizer;
	pipeline_info->pMultisampleState = &pi->multisampling;
	pipeline_info->pColorBlendState = &pi->color_blending;
	pipeline_info->layout = app->pipeline_layout;
	pipeline_info->renderPass = app->render_pass;
	pipeline_info->subpass = 0;
}

void	create_graphics_pipeline(t_app *app)
{
	t_pipeline_info					pi;
	VkShaderModule						vert;
	VkShaderModule						frag;
	VkGraphicsPipelineCreateInfo		pipeline_info;

	load_shader_modules(app, &vert, &frag);
	set_shader_stages(&pi, vert, frag);
	set_pipeline_fixed_states(app, &pi);
	create_pipeline_layout(app);
	pipeline_info = (VkGraphicsPipelineCreateInfo){0};
	fill_graphics_pipeline_info(app, &pi, &pipeline_info);
	if (vkCreateGraphicsPipelines(app->device, VK_NULL_HANDLE, 1,
			&pipeline_info, NULL, &app->graphics_pipeline) != VK_SUCCESS)
		ft_exit_error("Echec creation graphics pipeline");
	vkDestroyShaderModule(app->device, frag, NULL);
	vkDestroyShaderModule(app->device, vert, NULL);
}
