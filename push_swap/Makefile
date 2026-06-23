# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: leguiber <lenny.guibert@learner.42.tech    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/06/17 00:10:15 by leguiber          #+#    #+#              #
#    Updated: 2026/06/17 00:10:17 by leguiber         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS		= main.c \
			  parsing.c \
			  split_utils.c \
			  flags.c \
			  errors.c \
			  stack_utils.c \
			  utils.c \
			  utils_cost.c \
			  operations_swap.c \
			  operations_push.c \
			  operations_rotate.c \
			  operations_reverse.c \
			  ops_io.c \
			  push_phase.c \
			  algorithm.c \
			  algo_cost.c \
			  sort_simple.c \
			  bench.c

OBJS		= $(SRCS:.c=.o)
HEADER		= push_swap.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
