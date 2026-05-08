/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 23:30:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/04/27 19:14:22 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static t_color	calc_diffuse(const t_scene *scene, const t_hit *hit);
static t_color	calc_ambient(const t_scene *scene, t_color obj_color);

t_color	compute_light(const t_scene *scene, const t_hit *hit)
{
	t_color	ambient;
	t_color	diffuse;

	ambient = calc_ambient(scene, hit->color);
	if (is_in_shadow(scene, hit))
		return (ambient);
	diffuse = calc_diffuse(scene, hit);
	return (color_clamp(color_add(ambient, diffuse)));
}

static t_color	calc_ambient(const t_scene *scene, t_color obj_color)
{
	return (color_scale(color_multiply(obj_color, scene->ambient.color),
			scene->ambient.ratio));
}

static t_color	calc_diffuse(const t_scene *scene, const t_hit *hit)
{
	t_vec3	light_dir;
	double	diff;

	light_dir = vec_normalize(vec_sub(scene->light.pos, hit->point));
	diff = vec_dot(hit->normal, light_dir);
	if (diff < 0)
		diff = 0;
	return (color_scale(color_multiply(hit->color, scene->light.color), diff
			* scene->light.ratio));
}
