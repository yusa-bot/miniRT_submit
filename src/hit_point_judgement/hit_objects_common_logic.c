/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_objects_common_logic.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 11:04:18 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/02 18:13:40 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

// Return the point on the ray. P = origin + t * dir
t_point	ray_at(t_ray ray, double t)
{
	return (vec_add(ray.origin, vec_scale(ray.dir, t)));
}

// Quadratic formula : t = (-b ± √(b²-4ac)) / 2a
bool	solve_quadratic(double a, double b, double c, double t[2])
{
	double	disc;

	if (fabs(a) < EPSILON)
		return (false);
	disc = b * b - 4 * a * c;
	if (disc < 0)
		return (false);
	t[0] = (-b - sqrt(disc)) / (2 * a);
	t[1] = (-b + sqrt(disc)) / (2 * a);
	return (true);
}

double	get_nearest_t(double t[2])
{
	if (t[0] > EPSILON)
		return (t[0]);
	if (t[1] > EPSILON)
		return (t[1]);
	return (-1);
}

// Returns the intersection t with the plane.
double	hit_plane_t(t_ray ray, t_vec3 pos, t_vec3 normal)
{
	double	denom;
	double	t;

	denom = vec_dot(normal, ray.dir);
	if (fabs(denom) < EPSILON)
		return (-1);
	t = vec_dot(vec_sub(pos, ray.origin), normal) / denom;
	if (t < EPSILON)
		return (-1);
	return (t);
}

void	set_face_normal(t_hit *hit, t_ray ray, t_vec3 outward_normal)
{
	hit->front_face = vec_dot(ray.dir, outward_normal) < 0;
	if (hit->front_face)
		hit->normal = outward_normal;
	else
		hit->normal = vec_negate(outward_normal);
}
