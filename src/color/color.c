/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 22:40:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/04/16 22:45:16 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	color_to_int(t_color c)
{
	t_color	clamped;

	clamped = color_clamp(c);
	return (((int)clamped.x << 16) | ((int)clamped.y << 8) | (int)clamped.z);
}

t_color	color_scale(t_color c, double t)
{
	return (vec_new(c.x * t, c.y * t, c.z * t));
}

t_color	color_add(t_color a, t_color b)
{
	return (vec_new(a.x + b.x, a.y + b.y, a.z + b.z));
}

t_color	color_multiply(t_color a, t_color b)
{
	return (vec_new(a.x * b.x / 255.0, a.y * b.y / 255.0,
			a.z * b.z / 255.0));
}
