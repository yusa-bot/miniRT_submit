/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_ops.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 19:40:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/04/16 20:15:53 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

double	vec_dot(t_vec3 a, t_vec3 b)
{
	return (a.x * b.x + a.y * b.y + a.z * b.z);
}

t_vec3	vec_cross(t_vec3 a, t_vec3 b)
{
	return (vec_new(
			a.y * b.z - a.z * b.y,
			a.z * b.x - a.x * b.z,
			a.x * b.y - a.y * b.x));
}

t_vec3	vec_scale(t_vec3 v, double t)
{
	return (vec_new(v.x * t, v.y * t, v.z * t));
}

double	vec_norm_sq(t_vec3 v)
{
	return (vec_dot(v, v));
}

double	vec_norm(t_vec3 v)
{
	return (sqrt(vec_norm_sq(v)));
}
