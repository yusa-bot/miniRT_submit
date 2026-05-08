/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 20:30:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/03 16:53:32 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	put_pixel(t_mlx *mlx, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	dst = mlx->addr + (y * mlx->line_len + x * (mlx->bpp / 8));
	*(unsigned int *)dst = color;
}

void	cleanup_mlx(t_app *app)
{
	if (app->mlx.img)
		mlx_destroy_image(app->mlx.ptr, app->mlx.img);
	if (app->mlx.win)
		mlx_destroy_window(app->mlx.ptr, app->mlx.win);
	if (app->mlx.ptr)
	{
# ifdef __linux__
		mlx_destroy_display(app->mlx.ptr);
# endif
		free(app->mlx.ptr);
	}
}

void	init_mlx(t_app *app)
{
	app->mlx.ptr = mlx_init();
	if (!app->mlx.ptr)
		error_exit(&app->scene, "mlx_init failed");
	app->mlx.win = mlx_new_window(app->mlx.ptr, WIDTH, HEIGHT, "miniRT");
	if (!app->mlx.win)
	{
		cleanup_mlx(app);
		error_exit(&app->scene, "mlx_new_window failed");
	}
	app->mlx.img = mlx_new_image(app->mlx.ptr, WIDTH, HEIGHT);
	if (!app->mlx.img)
	{
		cleanup_mlx(app);
		error_exit(&app->scene, "mlx_new_image failed");
	}
	app->mlx.addr = mlx_get_data_addr(app->mlx.img, &app->mlx.bpp,
			&app->mlx.line_len, &app->mlx.endian);
}

void	run_mlx(t_app *app)
{
	mlx_key_hook(app->mlx.win, key_hook, app);
	mlx_hook(app->mlx.win, ON_DESTROY, 0, close_hook, app);
	mlx_hook(app->mlx.win, ON_EXPOSE, 0, expose_hook, app);
	mlx_loop(app->mlx.ptr);
}
