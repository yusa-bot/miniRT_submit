/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 23:40:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/04/16 23:13:18 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	free_scene(t_scene *scene)
{
	free_objects(scene->objects);
	scene->objects = NULL;
	free(scene->line);
	scene->line = NULL;
	free_split(scene->tokens);
	scene->tokens = NULL;
	free_split(scene->parts);
	scene->parts = NULL;
}

void	free_objects(t_obj *obj)
{
	t_obj	*tmp;

	while (obj)
	{
		tmp = obj->next;
		free(obj);
		obj = tmp;
	}
}
