# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ywang2 <ywang2@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/15 19:07:02 by ywang2            #+#    #+#              #
#    Updated: 2026/01/08 13:44:21 by ywang2           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS_DIR = ./src/

SRCS = pipe_split.c get_bin.c pipe_ult.c pipex.c 

CFILES = ${addprefix ${SRCS_DIR}, ${SRCS}}

OFILES = ${CFILES:.c=.o}

INCLUDES = -I ./include

NAME = pipex

CFLAGS = -Wall -Wextra -Werror -g


all: ${NAME}

${NAME}: ${OFILES}
	cc ${CFLAGS} ${INCLUDES} ${OFILES} -o ${NAME}

%.o: %.c
	cc ${CFLAGS} ${INCLUDES} -c $< -o $@

clean:
	rm -f ${OFILES}

fclean: clean
	rm -f ${NAME}

re: fclean all

.PHONY: all clean fclean re
