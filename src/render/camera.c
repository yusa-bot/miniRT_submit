/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 23:30:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/04/27 19:15:42 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static t_vec3	get_up_vector(t_vec3 forward);
static t_vec3	pixel_to_dir(t_camera cam, int x, int y, const t_vec3 *axes);

// Emit 1 / WIDTH×HEIGHT ray.
t_ray	get_ray(t_camera cam, int x, int y)
{
	t_vec3	forward;
	t_vec3	axes[3];

	forward = vec_normalize(cam.orient);
	axes[0] = vec_normalize(vec_cross(get_up_vector(forward), forward));
	axes[1] = vec_cross(forward, axes[0]);
	axes[2] = forward;
	return (ray_new(cam.pos, pixel_to_dir(cam, x, y, axes)));
}

// Find world_up
static t_vec3	get_up_vector(t_vec3 forward)
{
	t_vec3	world_up;

	world_up = vec_new(0, 1, 0);
	if (fabs(vec_dot(forward, world_up)) > 0.999)
		world_up = vec_new(0, 0, 1);
	return (world_up);
}

// pixel -> NDC -> direction
// dir = axes[0] * ndc_x + axes[1] * ndc_y + axes[2]
static t_vec3	pixel_to_dir(t_camera cam, int x, int y, const t_vec3 *axes)
{
	t_vec3	dir;
	double	ndc_x;
	double	ndc_y;

	ndc_x = (2.0 * (x + 0.5) / WIDTH - 1.0)
		* tan(cam.fov * M_PI / 360.0)
		* ((double)WIDTH / HEIGHT);
	ndc_y = (1.0 - 2.0 * (y + 0.5) / HEIGHT) * tan(cam.fov * M_PI / 360.0);
	dir = vec_add(vec_add(vec_scale(axes[0], ndc_x), vec_scale(axes[1], ndc_y)),
			axes[2]);
	return (vec_normalize(dir));
}
