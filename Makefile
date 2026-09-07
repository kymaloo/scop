NAME		= scop

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -Iinc
LDFLAGS		= -lglfw -lvulkan -lm

DEBUG_FLAGS		= -g3
RELEASE_FLAGS	= -O2 -DNDEBUG

MODE_FILE	= .mode

SRC		=	src/utils.c \
			src/window.c \
			src/debug.c \
			src/instance.c \
			src/surface.c \
			src/queue_family.c \
			src/physical_device.c \
			src/logical_device.c \
			src/swapchain.c \
			src/image_views.c \
			src/render_pass.c \
			src/pipeline_stages.c \
			src/pipeline_build.c \
			src/pipeline_finish.c \
			src/framebuffers.c \
			src/commands.c \
			src/sync_objects.c \
			src/init_vulkan.c \
			src/draw_frame.c \
			src/main_loop.c \
			src/cleanup.c \
			src/main.c

OBJ		= $(SRC:.c=.o)

all: debug

debug: CFLAGS += $(DEBUG_FLAGS)
debug: check_mode_debug $(NAME)

release: CFLAGS += $(RELEASE_FLAGS)
release: check_mode_release $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

check_mode_debug:
	@if [ "$$(cat $(MODE_FILE) 2>/dev/null)" != "debug" ]; then \
		$(MAKE) fclean; \
		echo "debug" > $(MODE_FILE); \
	fi

check_mode_release:
	@if [ "$$(cat $(MODE_FILE) 2>/dev/null)" != "release" ]; then \
		$(MAKE) fclean; \
		echo "release" > $(MODE_FILE); \
	fi

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME) $(MODE_FILE)

re: fclean all

.PHONY: all debug release clean fclean re check_mode_debug check_mode_release