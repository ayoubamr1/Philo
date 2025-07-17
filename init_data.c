/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 13:41:40 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/17 11:34:16 by ayameur          ###   ########.fr       */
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
			return (cleanup_mutex(data, i), 1);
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
		return (ft_putstr_fd("malloc failled\n", 2), 1);
	data->forks = malloc(sizeof(t_forks) * data->num_philo);
	if (!data->forks)
		return (ft_putstr_fd("malloc failled\n", 2), free(data->philos), 1);
	initialized_thread(data);
	if (pthread_mutex_init(&data->locked, NULL))
		return (free(data->philos), free(data->forks),
			cleanup_mutex(data, data->num_philo), 1);
	if (pthread_mutex_init(&data->write, NULL))
		return (free(data->philos), free(data->forks),
			pthread_mutex_destroy(&data->locked),
			cleanup_mutex(data, data->num_philo), 1);
	return (0);
}

void	clean(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philo)
		pthread_mutex_destroy(&data->forks[i++].mutex_fork);
	pthread_mutex_destroy(&data->locked);
	pthread_mutex_destroy(&data->write);
	free(data->forks);
	free(data->philos);
}

void	cleanup_mutex(t_data *data, int until)
{
	int	i;

	i = 0;
	while (i < until)
		pthread_mutex_destroy(&data->forks[i++].mutex_fork);
	ft_putstr_fd("mutex init failled \n", 2);
}
