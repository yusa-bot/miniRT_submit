# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/12 23:14:37 by ayusa             #+#    #+#              #
#    Updated: 2026/05/04 19:42:48 by ayusa            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        = miniRT

CC          = cc
CFLAGS      = -Wall -Wextra -Werror

DEPFLAGS    = -MMD -MP

SRCDIR      = src
OBJDIR      = obj
LIBFTDIR    = libft
INCDIR      = inc

C_INFO      = \033[1;36m
C_OK        = \033[1;32m
C_WARN      = \033[1;33m
C_RESET     = \033[0m
TAG         = [miniRT]

SRCS_NAME   = main.c \
              parser/parser.c \
              parser/parse_scene.c \
              parser/parse_object.c \
              parser/parse_utils.c \
              parser/parse_vec3.c \
              utils/error.c \
              utils/free.c \
              vector_ops/vec_basic.c \
              vector_ops/vec_calc.c \
              vector_ops/vec_utils.c \
              color/color.c \
              color/color_utils.c \
              hit_point_judgement/hit_objects_common_logic.c \
              hit_point_judgement/hit_sphere.c \
              hit_point_judgement/hit_plane.c \
              hit_point_judgement/hit_cylinder.c \
              render/render.c \
              render/camera.c \
              render/ray_new.c \
              light/light.c \
              light/shadow.c \
              window/window.c \
              window/hook.c

SRCS        = $(addprefix $(SRCDIR)/, $(SRCS_NAME))
OBJS        = $(addprefix $(OBJDIR)/, $(SRCS_NAME:.c=.o))
DEPS        = $(addprefix $(OBJDIR)/, $(SRCS_NAME:.c=.d))

LIBFT       = $(LIBFTDIR)/libft.a

UNAME       = $(shell uname)

# OSごとの設定切り替え
ifeq ($(UNAME), Darwin)
    MLX_DIR     = ./minilibx_opengl_20191021
    MLX_LIB     = $(MLX_DIR)/libmlx.a
    MLX_FLAGS   = -L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit
else
    MLX_DIR     = ./minilibx-linux
    MLX_LIB     = $(MLX_DIR)/libmlx.a
    MLX_FLAGS   = -L$(MLX_DIR) -lmlx -lXext -lX11
endif

INCLUDES    = -I $(INCDIR) -I $(LIBFTDIR) -I $(MLX_DIR)

all: $(NAME)

$(NAME): $(LIBFT) $(MLX_LIB) $(OBJS)
	@printf "$(C_INFO)==> $(TAG) linking $(NAME)...$(C_RESET)\n"
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_FLAGS) -lm -o $(NAME)
	@printf "$(C_OK)==> $(TAG) build complete: ./$(NAME)$(C_RESET)\n"

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT): FORCE
	@printf "$(C_INFO)==> $(TAG) building libft...$(C_RESET)\n"
	$(MAKE) -C $(LIBFTDIR)

$(MLX_LIB):
	@printf "$(C_INFO)==> $(TAG) building minilibx...$(C_RESET)\n"
	$(MAKE) -C $(MLX_DIR)
	@printf "$(C_OK)==> $(TAG) minilibx build complete$(C_RESET)\n"

clean:
	@printf "$(C_WARN)==> $(TAG) cleaning objects...$(C_RESET)\n"
	$(MAKE) -C $(LIBFTDIR) clean
	@printf "$(C_INFO)==> $(TAG) cleaning minilibx...$(C_RESET)\n"
	$(MAKE) -C $(MLX_DIR) clean
	@printf "$(C_OK)==> $(TAG) minilibx clean complete$(C_RESET)\n"
	rm -rf $(OBJDIR)
	@printf "$(C_OK)==> $(TAG) clean complete$(C_RESET)\n"

fclean:
	@printf "$(C_WARN)==> $(TAG) fclean...$(C_RESET)\n"
	$(MAKE) -C $(LIBFTDIR) fclean
	@printf "$(C_INFO)==> $(TAG) cleaning minilibx...$(C_RESET)\n"
	$(MAKE) -C $(MLX_DIR) clean
	@printf "$(C_OK)==> $(TAG) minilibx clean complete$(C_RESET)\n"
	rm -rf $(OBJDIR)
	rm -f $(NAME)
	@printf "$(C_OK)==> $(TAG) fclean complete$(C_RESET)\n"

re:
	$(MAKE) fclean
	$(MAKE) 

bonus: all

-include $(DEPS)

# $(LIBFT)に依存させるための空定義
FORCE:

.PHONY: all clean fclean re bonus FORCE
