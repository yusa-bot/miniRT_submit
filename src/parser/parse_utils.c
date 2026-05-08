/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 18:30:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/03 15:05:12 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

t_color	validate_color(t_scene *scene, const char *token, const char *ctx)
{
	t_color	c;

	c = parse_vec3(scene, token, ctx);
	if (c.x < 0 || c.x > 255 || c.y < 0 || c.y > 255 || c.z < 0 || c.z > 255)
		error_exit_ctx(scene, ctx, "color out of range [0,255]", token);
	if (c.x != floor(c.x) || c.y != floor(c.y) || c.z != floor(c.z))
		error_exit_ctx(scene, ctx, "color must be integer", token);
	return (c);
}

t_vec3	validate_orient(t_scene *scene, const char *token, const char *ctx)
{
	t_vec3	v;

	v = parse_vec3(scene, token, ctx);
	if (v.x < -1 || v.x > 1 || v.y < -1 || v.y > 1 || v.z < -1 || v.z > 1)
		error_exit_ctx(scene, ctx, "orient out of range [-1,1]", token);
	if (v.x == 0.0 && v.y == 0.0 && v.z == 0.0)
		error_exit_ctx(scene, ctx, "orient must not be zero vector", token);
	if (fabs(vec_norm_sq(v) - 1.0) > 2e-3)
		error_exit_ctx(scene, ctx,
			"orient must be normalized (length 1)", token);
	return (v);
}

int	count_tokens(char **tokens)
{
	int	i;

	i = 0;
	while (tokens[i])
		i++;
	return (i);
}
