/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 18:30:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/03 15:07:58 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

/* A 0.2 255,255,255 */
void	parse_ambient(char **tokens, t_scene *scene)
{
	if (scene->has_a)
		error_exit(scene, "duplicate ambient light");
	if (count_tokens(tokens) != 3)
		error_exit(scene, "ambient: wrong number of arguments");
	scene->ambient.ratio = parse_double(scene, tokens[1], "[A] ratio");
	if (scene->ambient.ratio < 0.0 || scene->ambient.ratio > 1.0)
		error_exit_ctx(scene, "[A] ratio", "out of range [0.0,1.0]", tokens[1]);
	scene->ambient.color = validate_color(scene, tokens[2], "[A] color");
	scene->has_a = true;
}

/* C -50,0,20 0,0,1 70 */
void	parse_camera(char **tokens, t_scene *scene)
{
	double	fov;

	if (scene->has_c)
		error_exit(scene, "duplicate camera");
	if (count_tokens(tokens) != 4)
		error_exit(scene, "camera: wrong number of arguments");
	scene->camera.pos = parse_vec3(scene, tokens[1], "[C] pos");
	scene->camera.orient = validate_orient(scene, tokens[2], "[C] orient");
	fov = parse_double(scene, tokens[3], "[C] fov");
	if (fov <= 0.0 || fov >= 180.0)
		error_exit_ctx(scene, "[C] fov",
			"out of range (0,180); "
			"0 and 180 are mathematically invalid", tokens[3]);
	scene->camera.fov = (int)fov;
	scene->has_c = true;
}

/* L -40,0,30 0.7 255,255,255 */
void	parse_light(char **tokens, t_scene *scene)
{
	if (scene->has_l)
		error_exit(scene, "duplicate light");
	if (count_tokens(tokens) != 4)
		error_exit(scene, "light: wrong number of arguments");
	scene->light.pos = parse_vec3(scene, tokens[1], "[L] pos");
	scene->light.ratio = parse_double(scene, tokens[2], "[L] ratio");
	if (scene->light.ratio < 0.0 || scene->light.ratio > 1.0)
		error_exit_ctx(scene, "[L] ratio", "out of range [0.0,1.0]", tokens[2]);
	scene->light.color = validate_color(scene, tokens[3], "[L] color");
	scene->has_l = true;
}
