/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 18:30:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/02 21:11:11 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	validate_filename(t_scene *scene, const char *filename);
static void	process_line(t_scene *scene);
static void	parse_line(char **tokens, t_scene *scene);
static void	validate_unique_object(t_scene *scene);

void	parse_file(const char *filename, t_scene *scene)
{
	int	fd;

	validate_filename(scene, filename);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_exit(scene, "cannot open file");
	scene->line = get_next_line(fd);
	while (scene->line)
	{
		process_line(scene);
		free(scene->line);
		scene->line = get_next_line(fd);
	}
	scene->line = NULL;
	close(fd);
	validate_unique_object(scene);
}

static void	validate_filename(t_scene *scene, const char *filename)
{
	size_t		len;
	const char	*base;

	len = ft_strlen(filename);
	if (len < 4 || ft_strcmp(filename + len - 3, ".rt") != 0)
		error_exit(scene, "invalid file extension (expected .rt)");
	base = ft_strrchr(filename, '/');
	if (base)
		base++;
	else
		base = filename;
	if (ft_strcmp(base, ".rt") == 0)
		error_exit(scene, "filename has no name part (just '.rt')");
}

static void	process_line(t_scene *scene)
{
	if (scene->line[ft_strlen(scene->line) - 1] == '\n')
		scene->line[ft_strlen(scene->line) - 1] = '\0';
	scene->tokens = ft_split(scene->line);
	if (scene->tokens && scene->tokens[0])
		parse_line(scene->tokens, scene);
	free_split(scene->tokens);
	scene->tokens = NULL;
}

static void	parse_line(char **tokens, t_scene *scene)
{
	if (!tokens || !tokens[0])
		return ;
	if (ft_strcmp(tokens[0], "A") == 0)
		parse_ambient(tokens, scene);
	else if (ft_strcmp(tokens[0], "C") == 0)
		parse_camera(tokens, scene);
	else if (ft_strcmp(tokens[0], "L") == 0)
		parse_light(tokens, scene);
	else if (ft_strcmp(tokens[0], "sp") == 0)
		parse_sphere(tokens, scene);
	else if (ft_strcmp(tokens[0], "pl") == 0)
		parse_plane(tokens, scene);
	else if (ft_strcmp(tokens[0], "cy") == 0)
		parse_cylinder(tokens, scene);
	else
		error_exit(scene, "unknown identifier");
}

static void	validate_unique_object(t_scene *scene)
{
	if (!scene->has_a)
		error_exit(scene, "missing ambient light (A)");
	if (!scene->has_c)
		error_exit(scene, "missing camera (C)");
	if (!scene->has_l)
		error_exit(scene, "missing light (L)");
}
