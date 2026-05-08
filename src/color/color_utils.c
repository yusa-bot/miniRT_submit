/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 22:43:47 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/03 15:50:19 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static double	clamp(double val, double min, double max)
{
	if (val < min)
		return (min);
	if (val > max)
		return (max);
	return (val);
}

// Each component is limited to 0-255.
t_color	color_clamp(t_color c)
{
	return (vec_new(clamp(c.x, 0, 255), clamp(c.y, 0, 255),
			clamp(c.z, 0, 255)));
}
