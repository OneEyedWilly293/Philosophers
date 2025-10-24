NAME = philo

CC := cc
CFLAGS := -Wall -Wextra -Werror
INCLUDE := -Iinclude

SRCS_PATH := ./src
OBJS_PATH := ./obj

SRCS := $(SRCS_PATH)/main.c \
			$(SRCS_PATH)/utils.c \
			$(SRCS_PATH)/print_state.c \
			$(SRCS_PATH)/philo_routine.c \
			$(SRCS_PATH)/philo_routine_utils.c \
			$(SRCS_PATH)/monitor_philo.c \
			$(SRCS_PATH)/manage_resources.c \



OBJS := $(SRCS:$(SRCS_PATH)/%.c=$(OBJS_PATH)/%.o)

#add -lpthread or -pthread if not on school pc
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
