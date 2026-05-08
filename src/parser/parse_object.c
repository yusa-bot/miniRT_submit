/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_object.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 18:30:00 by ayusa             #+#    #+#             */
/*   Updated: 2026/04/27 00:00:00 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static t_obj	*new_object(t_scene *scene, t_obj_type type,
					char *token, const char *ctx);
static void		add_object(t_scene *scene, t_obj *new_obj);

/* sp 0,0,20 20 255,0,0 */
void	parse_sphere(char **tokens, t_scene *scene)
{
	t_obj	*obj;

	if (count_tokens(tokens) != 4)
		error_exit(scene, "sphere: wrong number of arguments");
	obj = new_object(scene, SPHERE, tokens[3], "[sp] color");
	obj->data.sp.center = parse_vec3(scene, tokens[1], "[sp] center");
	obj->data.sp.diameter = parse_positive(scene, tokens[2], "[sp] diameter");
}

/* pl 0,0,0 0,1.0,0 255,0,225 */
void	parse_plane(char **tokens, t_scene *scene)
{
	t_obj	*obj;

	if (count_tokens(tokens) != 4)
		error_exit(scene, "plane: wrong number of arguments");
	obj = new_object(scene, PLANE, tokens[3], "[pl] color");
	obj->data.pl.pos = parse_vec3(scene, tokens[1], "[pl] pos");
	obj->data.pl.normal = validate_orient(scene, tokens[2], "[pl] normal");
}

/* cy 50.0,0.0,20.6 0,0,1.0 14.2 21.42 10,0,255 */
void	parse_cylinder(char **tokens, t_scene *scene)
{
	t_obj	*obj;

	if (count_tokens(tokens) != 6)
		error_exit(scene, "cylinder: wrong number of arguments");
	obj = new_object(scene, CYLINDER, tokens[5], "[cy] color");
	obj->data.cy.center = parse_vec3(scene, tokens[1], "[cy] center");
	obj->data.cy.orient = validate_orient(scene, tokens[2], "[cy] orient");
	obj->data.cy.diameter = parse_positive(scene, tokens[3], "[cy] diameter");
	obj->data.cy.height = parse_positive(scene, tokens[4], "[cy] height");
}

static t_obj	*new_object(t_scene *scene, t_obj_type type,
					char *token, const char *ctx)
{
	t_obj	*obj;

	obj = malloc(sizeof(t_obj));
	if (!obj)
		error_exit(scene, "malloc failed");
	obj->type = type;
	obj->next = NULL;
	add_object(scene, obj);
	obj->color = validate_color(scene, token, ctx);
	return (obj);
}

static void	add_object(t_scene *scene, t_obj *new_obj)
{
	t_obj	*last;

	if (!scene->objects)
	{
		scene->objects = new_obj;
		return ;
	}
	last = scene->objects;
	while (last->next)
		last = last->next;
	last->next = new_obj;
}
