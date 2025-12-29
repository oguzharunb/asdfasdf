/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_objs.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msengul <msengul@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/23 17:26:24 by msengul           #+#    #+#             */
/*   Updated: 2025/12/23 18:17:13 by msengul          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include <stdlib.h>
#include "get_next_line.h"

int	is_num(char *str)
{
	int i;

	i = 0;
	while (str[i] == ' ')
		i++;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	while (str[i] == ' ')
		i++;
	return (1);
}

void	parse_sphere(char *line, t_scene *scene)
{
	t_sphere	*sp;
	char		**split;

	sp = malloc(sizeof(t_sphere));
	if (!sp)
		exit_error("Malloc error", scene);
	split = ft_split(line, ' ');
	if (!split[1] || !split[2] || !split[3])
	{
		free(sp);
		free_split(split);
		exit_error("Missing Sphere parameters", scene);
	}
	sp->center = parse_vec3(split[1], scene);
	sp->radius = ft_atof(split[2]) / 2.0;
	sp->color = parse_rgb(split[3], scene);
	if (sp->color.r == -1 || atof_tester(split[2]) == 0)
	{
		free_split(split);
		free(sp);
		exit_error("Invalid Sphere format", scene);
	}
	sp->next = NULL;
	free_split(split);
	sphere_add_back(&scene->spheres, sp);
}

void	parse_plane(char *line, t_scene *scene)
{
	t_plane	*pl;
	char	**split;

	pl = malloc(sizeof(t_plane));
	if (!pl)
		exit_error("Malloc error", scene);
	split = ft_split(line, ' ');
	if (!split[1] || !split[2] || !split[3])
	{
		free(pl);
		free_split(split);
		exit_error("Missing Plane parameters", scene);
	}
	pl->point = parse_vec3(split[1], scene);
	pl->normal = vec_normalize(parse_vec3(split[2], scene));
	pl->color = parse_rgb(split[3], scene);
	if (pl->color.r == -1)
	{
		free_split(split);
		free(pl);
		exit_error("Invalid Plane format", scene);
	}
	pl->next = NULL;
	free_split(split);
	plane_add_back(&scene->planes, pl);
}

void	parse_cylinder(char *line, t_scene *scene)
{
	t_cylinder	*cy;
	char		**split;

	cy = malloc(sizeof(t_cylinder));
	if (!cy)
		exit_error("Malloc error", scene);
	split = ft_split(line, ' ');
	if (!split[1] || !split[2] || !split[3] || !split[4] || !split[5])
	{
		free(cy);
		free_split(split);
		exit_error("Missing Cylinder parameters", scene);
	}
	cy->center = parse_vec3(split[1], scene);
	cy->axis = vec_normalize(parse_vec3(split[2], scene));
	cy->radius = ft_atof(split[3]) / 2.0;
	cy->height = ft_atof(split[4]);
	cy->color = parse_rgb(split[5], scene);
	if (cy->color.r == -1 || atof_tester(split[3]) == 0 || atof_tester(split[4]) == 0)
	{
		free_split(split);
		free(cy);
		free(line);
		get_next_line(-1);
		exit_error("Invalid Cylinder format", scene);
	}
	cy->next = NULL;
	free_split(split);
	cylinder_add_back(&scene->cylinders, cy);
}
