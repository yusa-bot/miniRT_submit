/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 23:30:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/04/27 19:13:11 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static t_color	get_pixel_color(const t_scene *scene, int x, int y);
static bool		trace_ray(t_ray ray, const t_scene *scene, t_hit *closest);
static bool		hit_object(t_ray ray, const t_obj *obj, t_hit *hit);

// Search the entire ray of pixels -> Find the nearest object + lighting
void	render(t_app *app)
{
	int	x;
	int	y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			put_pixel(&app->mlx, x, y, color_to_int(get_pixel_color(&app->scene,
						x, y)));
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(app->mlx.ptr, app->mlx.win, app->mlx.img, 0, 0);
}

static t_color	get_pixel_color(const t_scene *scene, int x, int y)
{
	t_ray	ray;
	t_hit	hit;

	ray = get_ray(scene->camera, x, y);
	if (trace_ray(ray, scene, &hit))
		return (compute_light(scene, &hit));
	return (vec_new(0, 0, 0));
}

// Find the nearest object = objects visible from the camera
static bool	trace_ray(t_ray ray, const t_scene *scene, t_hit *closest)
{
	const t_obj	*obj;
	t_hit		tmp;
	bool		hit_anything;

	hit_anything = false;
	closest->t = INFINITY;
	obj = scene->objects;
	while (obj)
	{
		if (hit_object(ray, obj, &tmp) && tmp.t < closest->t)
		{
			hit_anything = true;
			*closest = tmp;
			closest->color = obj->color;
		}
		obj = obj->next;
	}
	return (hit_anything);
}

/*
Common Procedure
1. Formulate a conditional equation for a point on the object.
2. Substitute P = origin + t * dir.
3. Solve for t.
4. Find the point t on the ray.
*/
static bool	hit_object(t_ray ray, const t_obj *obj, t_hit *hit)
{
	if (obj->type == SPHERE)
		return (hit_sphere(ray, obj->data.sp, hit));
	if (obj->type == PLANE)
		return (hit_plane(ray, obj->data.pl, hit));
	if (obj->type == CYLINDER)
		return (hit_cylinder(ray, obj->data.cy, hit));
	return (false);
}
