NAME = scop
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17
RM = rm -rf

# Répertoires
SRC_DIR = src
OBJ_DIR = obj
INC_DIR = includes

LIBS = -lvulkan -lglfw
INCLUDES = -I$(INC_DIR)

SRCS = $(SRC_DIR)/main.cpp \
	$(SRC_DIR)/setupVulkan.cpp
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

RED     := \033[31m
YELLOW  := \033[33m
GREEN   := \033[32m
BLUE    := \033[34m
RESET   := \033[0m

all: $(NAME)

debug: CXXFLAGS += -g3
debug: all

release: CXXFLAGS += -O2 -DNDEBUG
release: re

$(NAME): $(OBJS)
	@echo "$(BLUE)Linking $(NAME)...$(RESET)"
	@$(CXX) $(OBJS) -o $(NAME) $(LIBS)
	@echo "$(GREEN)$(NAME) created!$(RESET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@echo "$(GREEN)Compiling $<$(RESET)"
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@echo "$(BLUE)Cleaning objects...$(RESET)"
	@$(RM) $(OBJ_DIR)

fclean: clean
	@echo "$(BLUE)Removing $(NAME)...$(RESET)"
	@$(RM) $(NAME)

re: fclean all

valgrind:
	valgrind --leak-check=full --show-leak-kinds=all -s ./scop

.PHONY: all clean fclean re valgrind debug