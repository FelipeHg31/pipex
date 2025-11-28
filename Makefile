# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: juan-her <juan-her@student.42madrid.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/26 00:50:39 by juan-her          #+#    #+#              #
#    Updated: 2025/11/26 18:41:06 by juan-her         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Werror -Wextra -g3
NAME = pipex
SRCLIBFT = ./libft
LIBFT = $(SRCLIBFT)/libft.a
SRC = main.c pipex.c utils.c
OBJ_URL = ./obj
OBJ = $(SRC:%.c=$(OBJ_URL)/%.o)
INCLUDE = -I$(SRCLIBFT)
RM = rm -rf

all: $(LIBFT) $(NAME)
	@echo "pipex ready."

$(NAME): $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) -L $(SRCLIBFT) -lft -o $(NAME)
	@echo "Finish $(NAME)"

$(LIBFT):
	@$(MAKE) -C $(SRCLIBFT)

$(OBJ_URL):
	@mkdir -p $(OBJ_URL)

$(OBJ_URL)/%.o: %.c | $(OBJ_URL)
	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	@$(MAKE) -C $(SRCLIBFT) clean
	@$(RM) $(OBJ_URL)
	@echo "Objects deleted."

fclean: clean
	@$(MAKE) -C $(SRCLIBFT) fclean
	@$(RM) $(NAME)
	@echo "Program deleted."

re: fclean all
	@echo "Re Program."

.PHONY: all clean fclean re
