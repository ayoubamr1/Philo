/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 13:41:40 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/07 17:53:08 by ayameur          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	initialized_thread(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philo)
	{
		if (pthread_mutex_init(&data->forks[i].mutex_fork, NULL))
		{	
			pthread_mutex_destroy(&data->forks[i].mutex_fork);
			return 0;
		}
		data->philos[i].id = i + 1;
		data->philos[i].meals = 0;
		data->philos[i].left_fork = &data->forks[i];
		data->philos[i].right_fork = &data->forks[(i + 1) % data->num_philo];
		data->philos[i].left_fork->fork_id = i;
		data->philos[i].right_fork->fork_id = (i + 1) % data->num_philo;
		data->philos[i].data = data;
		i++;
	}
	return (0);
}

int	initialized_data(t_data *data)
{
	data->philos = malloc(sizeof(t_philos) * data->num_philo);
	if (!data->philos)
		return (ft_putstr_fd("malloc failled\n", 2), 0);
	data->forks = malloc(sizeof(t_forks) * data->num_philo);
	if (!data->forks)
		return (ft_putstr_fd("malloc failled\n", 2),free(data->philos),
					0); /// free and ...
	initialized_thread(data);
	if (pthread_mutex_init(&data->locked, NULL))
		return (1); /// must free and destroy mutex
	if (pthread_mutex_init(&data->write, NULL))
		return (1); // must free and destroy mutex
	return (0);
}
