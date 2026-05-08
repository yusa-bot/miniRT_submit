/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 18:52:10 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/03 16:49:17 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	cleanup_and_exit(t_app *app)
{
	cleanup_mlx(app);
	free_scene(&app->scene);
	exit(0);
}

int	key_hook(int keycode, void *param)
{
	t_app	*app;

	app = (t_app *)param;
	if (keycode == K_ESC)
		cleanup_and_exit(app);
	return (0);
}

int	close_hook(void *param)
{
	t_app	*app;

	app = (t_app *)param;
	cleanup_and_exit(app);
	return (0);
}

int	expose_hook(void *param)
{
	t_app	*app;

	app = (t_app *)param;
	mlx_put_image_to_window(app->mlx.ptr, app->mlx.win, app->mlx.img, 0, 0);
	return (0);
}
