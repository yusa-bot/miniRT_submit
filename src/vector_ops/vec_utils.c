/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 19:40:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/04/27 19:09:59 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

// For the cos(θ).
t_vec3	vec_normalize(t_vec3 v)
{
	double	len;

	len = vec_norm(v);
	if (len == 0)
		return (vec_new(0, 0, 0));
	return (vec_scale(v, 1.0 / len));
}
