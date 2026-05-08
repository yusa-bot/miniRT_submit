/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 18:30:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/05/02 18:59:52 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	error_exit(t_scene *scene, const char *msg)
{
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd((char *)msg, 2);
	ft_putstr_fd("\n", 2);
	if (scene)
		free_scene(scene);
	exit(1);
}

void	error_exit_ctx(t_scene *scene, const char *ctx,
		const char *msg, const char *bad)
{
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd((char *)ctx, 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd((char *)msg, 2);
	if (bad)
	{
		ft_putstr_fd(" '", 2);
		ft_putstr_fd((char *)bad, 2);
		ft_putstr_fd("'", 2);
	}
	ft_putstr_fd("\n", 2);
	if (scene)
		free_scene(scene);
	exit(1);
}
