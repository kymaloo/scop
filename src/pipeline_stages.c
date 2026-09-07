#include "vulkan_app.h"

VkShaderModule	create_shader_module(t_app *app, char *code, size_t size)
{
	VkShaderModuleCreateInfo	create_info;
	VkShaderModule				module;

	create_info = (VkShaderModuleCreateInfo){0};
	create_info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	create_info.codeSize = size;
	create_info.pCode = (const uint32_t *)code;
	if (vkCreateShaderModule(app->device, &create_info, NULL,
			&module) != VK_SUCCESS)
		ft_exit_error("Echec creation shader module");
	return (module);
}

void	set_shader_stages(t_pipeline_info *pi, VkShaderModule vert,
			VkShaderModule frag)
{
	pi->stages[0] = (VkPipelineShaderStageCreateInfo){0};
	pi->stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	pi->stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
	pi->stages[0].module = vert;
	pi->stages[0].pName = "main";
	pi->stages[1] = (VkPipelineShaderStageCreateInfo){0};
	pi->stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	pi->stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
	pi->stages[1].module = frag;
	pi->stages[1].pName = "main";
}

void	set_vertex_input_state(t_pipeline_info *pi)
{
	pi->vertex_input = (VkPipelineVertexInputStateCreateInfo){0};
	pi->vertex_input.sType =
		VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
	pi->vertex_input.vertexBindingDescriptionCount = 0;
	pi->vertex_input.vertexAttributeDescriptionCount = 0;
}

void	set_input_assembly_state(t_pipeline_info *pi)
{
	pi->input_assembly = (VkPipelineInputAssemblyStateCreateInfo){0};
	pi->input_assembly.sType =
		VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
	pi->input_assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	pi->input_assembly.primitiveRestartEnable = VK_FALSE;
}

void	set_viewport_state(t_app *app, t_pipeline_info *pi)
{
	pi->viewport = (VkViewport){0};
	pi->viewport.width = (float)app->swap_chain_extent.width;
	pi->viewport.height = (float)app->swap_chain_extent.height;
	pi->viewport.minDepth = 0.0f;
	pi->viewport.maxDepth = 1.0f;
	pi->scissor = (VkRect2D){0};
	pi->scissor.extent = app->swap_chain_extent;
	pi->viewport_state = (VkPipelineViewportStateCreateInfo){0};
	pi->viewport_state.sType =
		VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
	pi->viewport_state.viewportCount = 1;
	pi->viewport_state.pViewports = &pi->viewport;
	pi->viewport_state.scissorCount = 1;
	pi->viewport_state.pScissors = &pi->scissor;
}
