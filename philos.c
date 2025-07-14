/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philos.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 14:52:24 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/14 16:56:09 by ayameur          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	*routine(void	*arg)
{
	t_philos	*philo;
	
	philo = (t_philos *)arg;
	if (philo->id % 2 != 0)
		ft_usleep(philo, philo->data->t_to_eat);
	while (1)
	{
		pthread_mutex_lock(&philo->data->locked);
		if (philo->data->simulation_ended)
		{
			pthread_mutex_unlock(&philo->data->locked);
			break ;
		}
		pthread_mutex_unlock(&philo->data->locked);
		is_eating(philo);
		pthread_mutex_lock(&philo->data->locked);
		if (philo->data->max_meals == philo->meals) //  7 == 7
		{
			philo->data->philos_fulled++;
			pthread_mutex_unlock(&philo->data->locked);
			break ;
		}
		pthread_mutex_unlock(&philo->data->locked);
		print_actions(philo, philo->id, SLEEPING);
		ft_usleep(philo, philo->data->t_to_sleep);
		print_actions(philo, philo->id, THINKING);
	}
	return (NULL);
}

void	*monitor(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	i = -1;
	while (++i < data->num_philo)
	{
		// pthread_mutex_lock(&data->write);
		// printf("philo [%d] => now time: %lu => dead time: %lu | result = %lu\n", 
		// 		data->philos[i].id, get_time(), data->philos[i].date_to_dead, get_time() - data->philos[i].date_to_dead);
		// pthread_mutex_unlock(&data->write);
		pthread_mutex_lock(&data->locked);
		if (get_time() >= data->philos[i].date_to_dead)
		{
			data->simulation_ended = 1;
			printf("%ld\t %d %s\n", get_time() - data->start_time, data->philos[i].id, DEAD);
			// print_actions(data->philos, data->philos[i].id, DEAD);
			pthread_mutex_unlock(&data->locked);
			return (NULL);
			// break;
		}
		if (data->philos_fulled == data->num_philo)
		{
			data->simulation_ended = 1;
			pthread_mutex_unlock(&data->locked);
			return (NULL);
		}
		pthread_mutex_unlock(&data->locked);
		if (i == data->num_philo - 1)
			i = -1;
	}
	return (NULL);
}

void	philos(t_data *data)
{
	int	i;
	struct timeval time;
	
	gettimeofday(&time, NULL);
	data->start_time = (time.tv_sec * 1000) + (time.tv_usec / 1000);
	// printf("start time = %ld\n", data->start_time);
	i = -1;
	while (++i < data->num_philo)
		data->philos[i].date_to_dead = data->start_time + data->t_to_die;
	if (pthread_create(&data->monitoring, NULL, monitor, data))
		return ;
	i = -1;
	while (++i < data->num_philo)
		if (pthread_create(&data->philos[i].thread, NULL, routine, &data->philos[i]))
			return ;
	i = -1;
	while (++i < data->num_philo)
		if (pthread_join(data->philos[i].thread, NULL))
			return ;
	// printf("%ld\n" , data->philos_fulled);
	if (pthread_join(data->monitoring, NULL))
		return ;
}
