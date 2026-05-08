/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_cylinder.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 23:00:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/03 15:04:50 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static double	hit_side(t_ray ray, t_cylinder_data cy);
static double	hit_caps(t_ray ray, t_cylinder_data cy);
static double	hit_cap(t_ray ray, t_vec3 center, t_vec3 axis,
					double radius);
static void		set_side_normal(t_ray ray, t_cylinder_data cy, t_hit *hit);

// Find t for sides or top/bottom cover, and return the closest intersection.
bool	hit_cylinder(t_ray ray, t_cylinder_data cy, t_hit *hit)
{
	double	side_t;
	double	cap_t;

	cy.orient = vec_normalize(cy.orient);
	side_t = hit_side(ray, cy);
	cap_t = hit_caps(ray, cy);
	if (side_t > 0 && (cap_t <= 0 || side_t < cap_t))
		hit->t = side_t;
	else if (cap_t > 0)
		hit->t = cap_t;
	else
		return (false);
	hit->point = ray_at(ray, hit->t);
	if (hit->t == side_t)
		set_side_normal(ray, cy, hit);
	else
		set_face_normal(hit, ray, cy.orient);
	return (true);
}

/*
|( P - C ) - dot(P - C, orient) * orient|² = r²
	dot(P - C, orient): Pのorient方向の長さ
P = origin + t * dir, oc = origin - C -> P - C = oc + t*dir
↓
|(oc + t*dir) - dot(oc + t*dir, orient) * orient|² = r²

*** = (oc - dot(oc, orient)*orient) + t*(dir - dot(dir, orient)*orient) ***
*** = A（ocの垂直成分）+ B（dirの垂直成分）***

|A + tB|² = r²
dot(A+tB, A+tB) = r²
dot(A,A) + 2t*dot(A,B) + t²*dot(B,B) = r²
t²*dot(B,B) + 2t*dot(A,B) + dot(A,A) - r² = 0

*** a = dot(B, B), b = 2*dot(A, B), c = dot(A, A)-r² ***

1. at² + bt + c = 0
2. The quadratic formula is used to find the positive and negative values ​
3. For each +- value, check cylinder height range.
*/

static double	hit_side(t_ray ray, t_cylinder_data cy)
{
	t_vec3	oc;
	double	abc[3];
	double	t[2];
	double	dot_oc;
	double	dot_dir;

	oc = vec_sub(ray.origin, cy.center);
	dot_oc = vec_dot(oc, cy.orient);
	dot_dir = vec_dot(ray.dir, cy.orient);
	abc[0] = vec_dot(ray.dir, ray.dir) - dot_dir * dot_dir;
	if (fabs(abc[0]) < EPSILON)
		return (-1);
	abc[1] = 2 * (vec_dot(oc, ray.dir) - dot_oc * dot_dir);
	abc[2] = vec_dot(oc, oc) - dot_oc * dot_oc
		- (cy.diameter / 2) * (cy.diameter / 2);
	if (!solve_quadratic(abc[0], abc[1], abc[2], t))
		return (-1);
	if (t[0] > EPSILON
		&& fabs(dot_oc + t[0] * dot_dir) <= cy.height / 2)
		return (t[0]);
	if (t[1] > EPSILON
		&& fabs(dot_oc + t[1] * dot_dir) <= cy.height / 2)
		return (t[1]);
	return (-1);
}

// Return the t of the lid/bottom lid that is closest to it.
static double	hit_caps(t_ray ray, t_cylinder_data cy)
{
	t_vec3	half;
	double	top;
	double	bot;

	half = vec_scale(cy.orient, cy.height / 2);
	top = hit_cap(ray, vec_add(cy.center, half),
			cy.orient, cy.diameter / 2);
	bot = hit_cap(ray, vec_sub(cy.center, half),
			cy.orient, cy.diameter / 2);
	if (top > 0 && (bot <= 0 || top < bot))
		return (top);
	if (bot > 0)
		return (bot);
	return (-1);
}

// Judgment hit_plane_t & inside a circle.
static double	hit_cap(t_ray ray, t_vec3 center, t_vec3 axis,
				double radius)
{
	double	t;

	t = hit_plane_t(ray, center, axis);
	if (t < 0)
		return (-1);
	if (vec_norm_sq(vec_sub(ray_at(ray, t), center)) > radius * radius)
		return (-1);
	return (t);
}

static void	set_side_normal(t_ray ray, t_cylinder_data cy, t_hit *hit)
{
	double	h;
	t_vec3	axis_point;
	t_vec3	outward;

	h = vec_dot(vec_sub(hit->point, cy.center), cy.orient);
	axis_point = vec_add(cy.center, vec_scale(cy.orient, h));
	outward = vec_normalize(vec_sub(hit->point, axis_point));
	set_face_normal(hit, ray, outward);
}
