# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: smolines <smolines@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/11/15 09:42:50 by smolines          #+#    #+#              #
#    Updated: 2024/11/19 17:37:04 by smolines         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME			= philo

BONUS			= philo_bonus

CC          	= cc

CFLAGS      	= -Wall -Wextra -Werror -g3 -pthread

HEADER_FILES	= philo.h

HEADER			= -I./include

SRC_PATH		= src/

OBJ_PATH		= obj/

RM 				= rm -rf

SRCS = philo.c \
	parsing.c \
	atol.c \
	error.c \
	threads.c \
	util.c \
	init.c \
	free.c \
	monitor.c \
	routine.c
	
SRCS_BONUS = 

SRCS_ALL = ${SRCS_BONUS} ${SRCS} 

OBJS = $(addprefix ${OBJ_PATH}, ${SRCS:.c=.o})

OBJS_BONUS = ${SRCS_BONUS:.c=.o}

OBJS_ALL = ${SRCS_ALL:.c=.o}

all: $(NAME)

bonus: ${BONUS}

$(NAME) : ${OBJS}
	${CC} ${CFLAGS} -o ${NAME} ${OBJS}  ${HEADER}

${OBJ_PATH}%.o:	${SRC_PATH}%.c
	@mkdir -p $(dir $@)
	${CC} ${CFLAGS} ${HEADER} -c $< -o $@

clean:
	rm -rf ${OBJ_PATH}

fclean: clean
	rm -rf $(NAME)

re: fclean all

norm:
	@norminette $(SRC_PATH)/ include/ | awk '/'Error'/ {print; found=1} END {if (!found) print "\033[0;35mNorm O.K.\033[0m"}'
	