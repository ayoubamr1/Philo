/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philos.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 14:52:24 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/06 18:33:47 by ayameur          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	*routine(void	*arg)
{
	t_philos	*philo;
	
	philo = (t_philos *)arg;
	if (philo->data->num_philo % 2 != 0)
		sleep(philo->data->t_to_eat);
	while (1)
	{
		is_eating(philo);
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
		if(pthread_join(data->philos[i++].thread, NULL))
			return ;
}
