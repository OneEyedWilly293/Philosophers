NAME = philo

CC := clang
CFLAGS := -Wall -Wextra -Wno-error
INCLUDE := -Iinclude

SRCS_PATH := ./src
OBJS_PATH := ./obj

SRCS := $(SRCS_PATH)/main.c \
			$(SRCS_PATH)/utils.c \
			$(SRCS_PATH)/print_state.c \
			$(SRCS_PATH)/philo_routine.c \
			$(SRCS_PATH)/philo_routine_utils.c \
# 			$(SRCS_PATH)/
# 			$(SRCS_PATH)/
# 			$(SRCS_PATH)/


OBJS := $(SRCS:$(SRCS_PATH)/%.c=$(OBJS_PATH)/%.o)

$(NAME) : $(OBJS)
		$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJS_PATH)/%.o : $(SRCS_PATH)/%.c
	@mkdir -p $(OBJS_PATH)
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

all : $(NAME)

clean :
		rm -f -r $(OBJS_PATH)

fclean: clean
		rm -f $(NAME)

re : fclean all

.PHONY : all clean fclean re
.SECONDARY : $(OBJS)
