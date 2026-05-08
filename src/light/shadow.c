/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadow.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 23:30:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/04/27 19:05:55 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static bool	hit_any_object(t_ray ray, t_obj *objects, double max_dist);

bool	is_in_shadow(const t_scene *scene, const t_hit *hit)
{
	t_vec3	light_dir;
	double	dist;
	t_ray	shadow_ray;

	light_dir = vec_sub(scene->light.pos, hit->point);
	dist = vec_norm(light_dir);
	if (dist == 0)
		return (false);
	light_dir = vec_scale(light_dir, 1.0 / dist);
	shadow_ray = ray_new(
			vec_add(hit->point, vec_scale(hit->normal, EPSILON)),
			light_dir);
	return (hit_any_object(shadow_ray, scene->objects, dist));
}

static bool	hit_any_object(t_ray ray, t_obj *objects, double max_dist)
{
	t_hit	tmp;

	while (objects)
	{
		if (objects->type == SPHERE
			&& hit_sphere(ray, objects->data.sp, &tmp) && tmp.t < max_dist)
			return (true);
		if (objects->type == PLANE
			&& hit_plane(ray, objects->data.pl, &tmp) && tmp.t < max_dist)
			return (true);
		if (objects->type == CYLINDER
			&& hit_cylinder(ray, objects->data.cy, &tmp) && tmp.t < max_dist)
			return (true);
		objects = objects->next;
	}
	return (false);
}
