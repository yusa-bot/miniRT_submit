/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 23:18:24 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/02 15:01:09 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	main(int argc, char **argv)
{
	t_app	app;

	ft_bzero(&app, sizeof(t_app));
	if (argc != 2)
		error_exit(&app.scene, "usage: ./miniRT <scene.rt>");
	parse_file(argv[1], &app.scene);
	init_mlx(&app);
	render(&app);
	run_mlx(&app);
	free_scene(&app.scene);
	return (0);
}
