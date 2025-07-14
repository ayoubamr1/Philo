/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 12:17:25 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/14 16:53:41 by ayameur          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	check_if_num(char **av)
{
	int	i;
	
	i = 1;
	while (av[i])
	{
		if (ft_atoi(av[i]) <= -1)
			return (0);
		i++;
	}
	return (1);
}

int	parse_input(t_data *program, char **av)
{
	
	if (!check_if_num(av))
		return (0);	
	
	program->num_philo = ft_atoi(av[1]);
	program->t_to_die = ft_atoi(av[2]);
	program->t_to_eat = ft_atoi(av[3]);
	program->t_to_sleep = ft_atoi(av[4]);
	if (!av[5])
		program->max_meals = -1;
	else
		program->max_meals = ft_atoi(av[5]);
	program->start_time = 0;
	program->simulation_ended = 0;
	program->philos_fulled = 0;
	// printf("num philo %ld\n", program->num_philo);
	// printf("time to die %ld\n", program->t_to_die);
	// printf("time to eat %ld\n", program->t_to_eat);
	// printf("time to sleep %ld\n", program->t_to_sleep);
	return (1);
}
