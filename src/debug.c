#include "vulkan_app.h"
#include <stdio.h>

static VKAPI_ATTR VkBool32 VKAPI_CALL	debug_callback(
	VkDebugUtilsMessageSeverityFlagBitsEXT severity,
	VkDebugUtilsMessageTypeFlagsEXT type,
	const VkDebugUtilsMessengerCallbackDataEXT *data, void *user_data)
{
	(void)type;
	(void)user_data;
	if (severity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
		fprintf(stderr, "[validation] %s\n", data->pMessage);
	return (VK_FALSE);
}

void	populate_debug_messenger_create_info(
			VkDebugUtilsMessengerCreateInfoEXT *create_info)
{
	create_info->sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
	create_info->messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT
		| VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT
		| VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
	create_info->messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT
		| VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT
		| VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
	create_info->pfnUserCallback = debug_callback;
	create_info->pNext = NULL;
	create_info->pUserData = NULL;
	create_info->flags = 0;
}

void	setup_debug_messenger(t_app *app)
{
	VkDebugUtilsMessengerCreateInfoEXT	create_info;
	PFN_vkCreateDebugUtilsMessengerEXT	func;

	if (!ENABLE_VALIDATION_LAYERS)
		return ;
	populate_debug_messenger_create_info(&create_info);
	func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(
			app->instance, "vkCreateDebugUtilsMessengerEXT");
	if (!func || func(app->instance, &create_info, NULL,
			&app->debug_messenger) != VK_SUCCESS)
		ft_exit_error("Echec creation debug messenger");
}
