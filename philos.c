/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philos.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 14:52:24 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/04 18:27:07 by ayameur          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	*routine(void	*arg)
{
	t_philos	*philos;
	
	philos = (t_philos *)arg;
	while (1)
	{
		if (get_time() > philos->date_to_dead)
		{
			printf("philo %d is dead \n", philos->id);
			break ;
		}
		printf("philo %d is thinking \n", philos->id);
		usleep(500 * 1000);
		
		printf("philo %d is eating \n", philos->id);
		philos->date_to_dead = get_time() + philos->data->t_to_die;
		usleep(philos->data->t_to_eat * 1000);

		printf("philo %d is sleeping \n", philos->id);
		usleep(philos->data->t_to_sleep * 1000);
	}
	return (NULL);
}

void	philos(t_data *data)
{
	int	i;
	struct timeval time;
	
	i = 0;
	gettimeofday(&time, NULL);
	data->start_time = (time.tv_sec * 1000) + (time.tv_usec / 1000);
	while (i < data->num_philo)
	{
		data->philos[i].date_to_dead = data->start_time + data->t_to_die;
		i++;
	}
	i = 0;
	while (i < data->num_philo)
	{
		if (pthread_create(&data->philos[i].thread, NULL, routine, &data->philos[i]))
			return ;
		i++;
	}
	i = 0;
	while (i < data->num_philo)
	{
		if(pthread_join(data->philos[i].thread, NULL))
			return ;
		i++;
	}
}
