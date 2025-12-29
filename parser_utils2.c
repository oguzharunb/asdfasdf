/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msengul <msengul@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/23 17:24:23 by msengul           #+#    #+#             */
/*   Updated: 2025/12/23 17:41:58 by msengul          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "parser.h"
#include "get_next_line.h"

int	get_color_value(char *str, t_scene *scene, char **rgb_split, char **split, char *line)
{
	int	i;
	int	res;

	i = 0;
	res = 0;
	if (!str || !str[0])
	{
		free_split(split);
		free_split(rgb_split);
		free(line);
		get_next_line(-1);
		exit_error("Error: Missing color value", scene);
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + (str[i] - '0');
		i++;
	}
	if (str[i] != '\0' && str[i] != '\n')
	{
		free_split(split);
		free_split(rgb_split);
		free(line);
		get_next_line(-1);
		exit_error("Error: Invalid character in color definition", scene);
	}
	return (res);
}

void	parse_decimal(char *str, int *i, double *res, double *factor)
{
	if (str[*i] == '.')
	{
		(*i)++;
		while (str[*i] >= '0' && str[*i] <= '9')
		{
			*res = *res * 10 + (str[*i] - '0');
			*factor *= 10.0;
			(*i)++;
		}
	}
}

int	check_filename(char *filename)
{
	int	i;

	i = 0;
	while (filename[i])
	{
		if (filename[i] == '.'
			&& filename[i + 1] == 'r'
			&& filename[i + 2] == 't'
			&& filename[i + 3] == '\0')
			return (1);
		i++;
	}
	return (0);
}
