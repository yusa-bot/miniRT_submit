/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_number.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 00:00:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/04/27 16:43:48 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static bool	is_valid_double_str(const char *s)
{
	bool	seen_digit;
	bool	seen_dot;

	if (!s || !*s)
		return (false);
	if (*s == '+' || *s == '-')
		s++;
	seen_digit = false;
	seen_dot = false;
	while (*s)
	{
		if (*s >= '0' && *s <= '9')
			seen_digit = true;
		else if (*s == '.' && !seen_dot)
			seen_dot = true;
		else
			return (false);
		s++;
	}
	return (seen_digit);
}

double	parse_double(t_scene *scene, const char *str, const char *ctx)
{
	double	v;

	if (!is_valid_double_str(str))
		error_exit_ctx(scene, ctx, "invalid number", str);
	v = ft_atod(str);
	if (isinf(v) || isnan(v))
		error_exit_ctx(scene, ctx, "number overflow", str);
	return (v);
}

double	parse_positive(t_scene *scene, const char *str, const char *ctx)
{
	double	v;

	v = parse_double(scene, str, ctx);
	if (v <= 0.0)
		error_exit_ctx(scene, ctx, "must be > 0", str);
	return (v);
}

t_vec3	parse_vec3(t_scene *scene, const char *str, const char *ctx)
{
	t_vec3	v;

	scene->parts = ft_split_c(str, ',');
	if (!scene->parts || count_tokens(scene->parts) != 3)
		error_exit_ctx(scene, ctx, "invalid vector format", str);
	v.x = parse_double(scene, scene->parts[0], ctx);
	v.y = parse_double(scene, scene->parts[1], ctx);
	v.z = parse_double(scene, scene->parts[2], ctx);
	free_split(scene->parts);
	scene->parts = NULL;
	return (v);
}
