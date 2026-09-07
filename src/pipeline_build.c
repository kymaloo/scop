#include "vulkan_app.h"
#include <stdlib.h>

static void	set_rasterizer_state(t_pipeline_info *pi)
{
	pi->rasterizer = (VkPipelineRasterizationStateCreateInfo){0};
	pi->rasterizer.sType =
		VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
	pi->rasterizer.depthClampEnable = VK_FALSE;
	pi->rasterizer.rasterizerDiscardEnable = VK_FALSE;
	pi->rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
	pi->rasterizer.lineWidth = 1.0f;
	pi->rasterizer.cullMode = VK_CULL_MODE_BACK_BIT;
	pi->rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
	pi->rasterizer.depthBiasEnable = VK_FALSE;
}

static void	set_multisample_state(t_pipeline_info *pi)
{
	pi->multisampling = (VkPipelineMultisampleStateCreateInfo){0};
	pi->multisampling.sType =
		VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
	pi->multisampling.sampleShadingEnable = VK_FALSE;
	pi->multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
}

static void	set_color_blend_state(t_pipeline_info *pi)
{
	pi->color_blend_attachment = (VkPipelineColorBlendAttachmentState){0};
	pi->color_blend_attachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT
		| VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT
		| VK_COLOR_COMPONENT_A_BIT;
	pi->color_blend_attachment.blendEnable = VK_FALSE;
	pi->color_blending = (VkPipelineColorBlendStateCreateInfo){0};
	pi->color_blending.sType =
		VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
	pi->color_blending.logicOpEnable = VK_FALSE;
	pi->color_blending.attachmentCount = 1;
	pi->color_blending.pAttachments = &pi->color_blend_attachment;
}

void	create_pipeline_layout(t_app *app)
{
	VkPipelineLayoutCreateInfo	layout_info;

	layout_info = (VkPipelineLayoutCreateInfo){0};
	layout_info.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	if (vkCreatePipelineLayout(app->device, &layout_info, NULL,
			&app->pipeline_layout) != VK_SUCCESS)
		ft_exit_error("Echec creation pipeline layout");
}

void	set_pipeline_fixed_states(t_app *app, t_pipeline_info *pi)
{
	set_vertex_input_state(pi);
	set_input_assembly_state(pi);
	set_viewport_state(app, pi);
	set_rasterizer_state(pi);
	set_multisample_state(pi);
	set_color_blend_state(pi);
}
