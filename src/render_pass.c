#include "vulkan_app.h"

static void	fill_color_attachment(t_app *app,
				VkAttachmentDescription *attachment)
{
	attachment->format = app->swap_chain_image_format;
	attachment->samples = VK_SAMPLE_COUNT_1_BIT;
	attachment->loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	attachment->storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	attachment->stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
	attachment->stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	attachment->initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	attachment->finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
}

static void	fill_subpass_dependency(VkSubpassDependency *dependency)
{
	dependency->srcSubpass = VK_SUBPASS_EXTERNAL;
	dependency->dstSubpass = 0;
	dependency->srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency->srcAccessMask = 0;
	dependency->dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency->dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
}

static void	fill_subpass(VkSubpassDescription *subpass,
				VkAttachmentReference *color_ref)
{
	color_ref->attachment = 0;
	color_ref->layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
	subpass->pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	subpass->colorAttachmentCount = 1;
	subpass->pColorAttachments = color_ref;
}

static void	fill_render_pass_create_info(VkRenderPassCreateInfo *create_info,
				VkAttachmentDescription *attachment,
				VkSubpassDescription *subpass,
				VkSubpassDependency *dependency)
{
	create_info->sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
	create_info->attachmentCount = 1;
	create_info->pAttachments = attachment;
	create_info->subpassCount = 1;
	create_info->pSubpasses = subpass;
	create_info->dependencyCount = 1;
	create_info->pDependencies = dependency;
}

void	create_render_pass(t_app *app)
{
	VkAttachmentDescription	color_attachment;
	VkAttachmentReference	color_ref;
	VkSubpassDescription	subpass;
	VkSubpassDependency		dependency;
	VkRenderPassCreateInfo	create_info;

	color_attachment = (VkAttachmentDescription){0};
	fill_color_attachment(app, &color_attachment);
	subpass = (VkSubpassDescription){0};
	fill_subpass(&subpass, &color_ref);
	dependency = (VkSubpassDependency){0};
	fill_subpass_dependency(&dependency);
	create_info = (VkRenderPassCreateInfo){0};
	fill_render_pass_create_info(&create_info, &color_attachment, &subpass,
		&dependency);
	if (vkCreateRenderPass(app->device, &create_info, NULL,
			&app->render_pass) != VK_SUCCESS)
		ft_exit_error("Echec creation render pass");
}
