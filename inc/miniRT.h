/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   miniRT.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayusa <ayusa@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 23:18:41 by ayusa             #+#    #+#             */
/*   Updated: 2026/04/27 18:57:08 by ayusa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <stdbool.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <math.h>
# include <fcntl.h>

# include "key_codes.h"
# include "libft.h"
# include "mlx.h"

# define WIDTH 800
# define HEIGHT 600
# define EPSILON 1e-6

// param ------------------------------------------

typedef struct s_vec3
{
	double	x;
	double	y;
	double	z;
}	t_vec3;

typedef t_vec3	t_point;
typedef t_vec3	t_color;

// ray tracing ------------------------------------------

typedef struct s_ray
{
	t_point	origin;
	t_vec3	dir;
}	t_ray;

typedef struct s_hit
{
	double	t;
	t_point	point;
	t_vec3	normal;
	t_color	color;
	bool	front_face;
}	t_hit;

// unique object ------------------------------------------

typedef struct s_ambient
{
	double	ratio;
	t_color	color;
}	t_ambient;

typedef struct s_camera
{
	t_vec3	pos;
	t_vec3	orient;
	int		fov;
}	t_camera;

typedef struct s_light
{
	t_vec3	pos;
	double	ratio;
	t_color	color;
}	t_light;

// object ------------------------------------------

typedef struct s_sphere_data
{
	t_vec3	center;
	double	diameter;
}	t_sphere_data;

typedef struct s_plane_data
{
	t_vec3	pos;
	t_vec3	normal;
}	t_plane_data;

typedef struct s_cylinder_data
{
	t_vec3	center;
	t_vec3	orient;
	double	diameter;
	double	height;
}	t_cylinder_data;

typedef enum e_obj_type
{
	SPHERE,
	PLANE,
	CYLINDER
}	t_obj_type;

typedef union u_obj_data
{
	t_sphere_data	sp;
	t_plane_data	pl;
	t_cylinder_data	cy;
}	t_obj_data;

typedef struct s_obj
{
	t_obj_type		type;
	t_obj_data		data;
	t_color			color;
	struct s_obj	*next;
}	t_obj;

// scene ------------------------------------------

typedef struct s_scene
{
	bool		has_a;
	bool		has_c;
	bool		has_l;
	t_ambient	ambient;
	t_camera	camera;
	t_light		light;
	t_obj		*objects;
	char		*line;
	char		**tokens;
	char		**parts;
}	t_scene;

// miniLibX ------------------------------------------

typedef struct s_mlx
{
	void	*ptr;
	void	*win;
	void	*img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
}	t_mlx;

// app ------------------------------------------

typedef struct s_app
{
	t_mlx	mlx;
	t_scene	scene;
}	t_app;

// vector ops ------------------------------------------

t_vec3	vec_new(double x, double y, double z);
t_vec3	vec_add(t_vec3 a, t_vec3 b);
t_vec3	vec_sub(t_vec3 a, t_vec3 b);
t_vec3	vec_negate(t_vec3 v);
double	vec_dot(t_vec3 a, t_vec3 b);
t_vec3	vec_cross(t_vec3 a, t_vec3 b);
t_vec3	vec_scale(t_vec3 v, double t);
double	vec_norm_sq(t_vec3 v);
double	vec_norm(t_vec3 v);
t_vec3	vec_normalize(t_vec3 v);

// ray ------------------------------------------

# define EPSILON 1e-6

t_ray	ray_new(t_point origin, t_vec3 dir);
t_point	ray_at(t_ray ray, double t);
bool	solve_quadratic(double a, double b, double c, double t[2]);
double	get_nearest_t(double t[2]);
double	hit_plane_t(t_ray ray, t_vec3 pos, t_vec3 normal);
void	set_face_normal(t_hit *hit, t_ray ray, t_vec3 outward_normal);
bool	hit_sphere(t_ray ray, t_sphere_data sp, t_hit *hit);
bool	hit_plane(t_ray ray, t_plane_data pl, t_hit *hit);
bool	hit_cylinder(t_ray ray, t_cylinder_data cy, t_hit *hit);

// color ------------------------------------------

t_color	color_clamp(t_color c);
int		color_to_int(t_color c);
t_color	color_scale(t_color c, double t);
t_color	color_add(t_color a, t_color b);
t_color	color_multiply(t_color a, t_color b);

// render ------------------------------------------

t_ray	get_ray(t_camera cam, int x, int y);
bool	is_in_shadow(const t_scene *scene, const t_hit *hit);
t_color	compute_light(const t_scene *scene, const t_hit *hit);
void	render(t_app *app);

// window ------------------------------------------

void	init_mlx(t_app *app);
void	cleanup_mlx(t_app *app);
void	put_pixel(t_mlx *mlx, int x, int y, int color);
void	run_mlx(t_app *app);

int		key_hook(int keycode, void *param);
int		close_hook(void *param);
int		expose_hook(void *param);

// utils ------------------------------------------

void	error_exit(t_scene *scene, const char *msg);
void	error_exit_ctx(t_scene *scene, const char *ctx,
			const char *msg, const char *bad);
void	free_scene(t_scene *scene);
void	free_objects(t_obj *obj);

// parser utils ------------------------------------------

int		count_tokens(char **tokens);
t_color	validate_color(t_scene *scene, const char *token, const char *ctx);
t_vec3	validate_orient(t_scene *scene, const char *token, const char *ctx);
t_vec3	parse_vec3(t_scene *scene, const char *str, const char *ctx);
double	parse_double(t_scene *scene, const char *str, const char *ctx);
double	parse_positive(t_scene *scene, const char *str, const char *ctx);

// parser ------------------------------------------

void	parse_ambient(char **tokens, t_scene *scene);
void	parse_camera(char **tokens, t_scene *scene);
void	parse_light(char **tokens, t_scene *scene);
void	parse_sphere(char **tokens, t_scene *scene);
void	parse_plane(char **tokens, t_scene *scene);
void	parse_cylinder(char **tokens, t_scene *scene);
void	parse_file(const char *filename, t_scene *scene);

#endif
