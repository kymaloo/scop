NAME = scop

CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -rf

# Répertoires
SRC_DIR = src
OBJ_DIR = obj
INC_DIR = includes

LIBS = -lvulkan -lglfw
INCLUDES = -I$(INC_DIR)

SRCS =  $(SRC_DIR)/main.c 

OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

RED     := \033[31m
YELLOW  := \033[33m
GREEN   := \033[32m
BLUE    := \033[34m
RESET   := \033[0m

all: $(NAME)

$(NAME): $(OBJS)
	@echo "$(BLUE)Linking $(NAME)...$(RESET)"
	@$(CC) $(OBJS) -o $(NAME) $(LIBS)
	@echo "$(GREEN)$(NAME) created!$(RESET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "$(GREEN)Compiling $<$(RESET)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@echo "$(BLUE)Cleaning objects...$(RESET)"
	@$(RM) $(OBJ_DIR)

fclean: clean
	@echo "$(BLUE)Removing $(NAME)...$(RESET)"
	@$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re