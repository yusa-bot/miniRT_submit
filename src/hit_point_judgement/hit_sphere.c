/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_sphere.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 23:00:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/02 17:49:35 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

/*
|P - C|² = r²
P = origin + t * dir
↓
|origin + t*dir - C|² = r²
|oc + t*dir|² = r²
dot(oc + t*dir, oc + t*dir) = r²
dot(oc, oc) + 2t*dot(oc, dir) + t²*dot(dir, dir) = r²
t²*dot(dir, dir) + 2t*dot(oc, dir) + dot(oc, oc) - r² = 0
a*t² + b*t + c = 0

a: dot(dir, dir)
b: 2*dot(oc, dir)
c: dot(oc, oc) - r²
*/

bool	hit_sphere(t_ray ray, t_sphere_data sp, t_hit *hit)
{
	t_vec3	oc;
	double	abc[3];
	double	t[2];

	oc = vec_sub(ray.origin, sp.center);
	abc[0] = vec_dot(ray.dir, ray.dir);
	abc[1] = 2.0 * vec_dot(oc, ray.dir);
	abc[2] = vec_dot(oc, oc) - (sp.diameter / 2) * (sp.diameter / 2);
	if (!solve_quadratic(abc[0], abc[1], abc[2], t))
		return (false);
	hit->t = get_nearest_t(t);
	if (hit->t < 0)
		return (false);
	hit->point = ray_at(ray, hit->t);
	set_face_normal(hit,
		ray, vec_normalize(vec_sub(hit->point, sp.center)));
	return (true);
}
