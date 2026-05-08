/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_plane.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 23:00:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/02 17:31:23 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

/*
P = origin + t * dir

dot(P - pl.pos, normal) = 0
↓
dot(origin + t * dir - pl.pos, normal) = 0
dot(origin - pl.pos, normal) + t * dot(dir, normal) = 0
t = dot(pl.pos - origin, normal) / dot(dir, normal)
t =    vec_dot(oc, pl.normal)    /      denom
*/

bool	hit_plane(t_ray ray, t_plane_data pl, t_hit *hit)
{
	hit->t = hit_plane_t(ray, pl.pos, pl.normal);
	if (hit->t < 0)
		return (false);
	hit->point = ray_at(ray, hit->t);
	set_face_normal(hit, ray, pl.normal);
	return (true);
}
