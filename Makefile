# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: juan-her <juan-her@student.42madrid.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/26 00:50:39 by juan-her          #+#    #+#              #
#    Updated: 2025/12/05 20:39:43 by juan-her         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Werror -Wextra -g3
NAME = pipex
NAME_BONUS = pipex_bonus
SRCLIBFT = ./libft
LIBFT = $(SRCLIBFT)/libft.a
SRC = main.c pipex.c utils.c
SRC_BONUS = main_bonus.c pipex_bonus.c utils_bonus.c gnl_bonus.c
OBJ_URL = ./obj
OBJ_URL_BONUS = ./obj_bonus
OBJ = $(SRC:%.c=$(OBJ_URL)/%.o)
OBJ_BONUS = $(SRC_BONUS:%.c=$(OBJ_URL_BONUS)/%.o)
INCLUDE = -I$(SRCLIBFT)
RM = rm -rf

all: $(LIBFT) $(NAME)
	@echo "pipex ready."

$(NAME): $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) -L $(SRCLIBFT) -lft -o $(NAME)
	@echo "Finish $(NAME)"

$(NAME_BONUS) : $(LIBFT) $(OBJ_BONUS)
	@$(CC) $(CFLAGS) $(OBJ_BONUS) -L $(SRCLIBFT) -lft -o $(NAME_BONUS)
	@echo "Finish $(NAME_BONUS)"

$(LIBFT):
	@$(MAKE) -C $(SRCLIBFT)

$(OBJ_URL):
	@mkdir -p $(OBJ_URL)

$(OBJ_URL_BONUS):
	@mkdir -p $(OBJ_URL_BONUS)

$(OBJ_URL)/%.o: %.c | $(OBJ_URL)
	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

$(OBJ_URL_BONUS)/%.o: %.c | $(OBJ_URL_BONUS)
	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

bonus: $(NAME_BONUS)

clean:
	@$(MAKE) -C $(SRCLIBFT) clean
	@$(RM) $(OBJ_URL_BONUS)
	@$(RM) $(OBJ_URL)
	@echo "Objects deleted."

fclean: clean
	@$(MAKE) -C $(SRCLIBFT) fclean
	@$(RM) $(NAME_BONUS)
	@$(RM) $(NAME)
	@echo "Program deleted."

re: fclean all
	@echo "Re Program."

.PHONY: all clean fclean re
