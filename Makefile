NAME		= get_next_line.a
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
AR			= ar rcs
RM			= rm -f

SRCS		= get_next_line.c \
			  get_next_line_utils.c

BONUS_SRCS	= get_next_line_bonus.c \
			  get_next_line_utils_bonus.c

OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all:	$(NAME)

$(NAME): $(OBJS)
	$(RM) $(NAME) .bonus
	$(AR) $(NAME) $(OBJS)

bonus:	.bonus

.bonus: $(BONUS_OBJS)
	$(RM) $(NAME)
	$(AR) $(NAME) $(BONUS_OBJS)
	touch .bonus

%.o: %.c get_next_line.h get_next_line_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(BONUS_OBJS) .bonus

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re
