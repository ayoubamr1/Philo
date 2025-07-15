/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philos.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 14:52:24 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/15 12:57:07 by ayameur          ###   ########.fr       */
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
		if (simulation_ended(philo))
			break ;
		is_eating(philo);
		pthread_mutex_lock(&philo->data->locked);
		if (philo->data->max_meals == philo->meals)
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
	size_t	timenow;

	data = (t_data *)arg;
	i = -1;
	while (++i < data->num_philo)
	{
		pthread_mutex_lock(&data->locked);
		timenow = get_time();
		if (timenow >= data->philos[i].date_to_dead)
		{
			printf("%ld\t %d %s\n", timenow - data->start_time, data->philos[i].id, DEAD);
			return(data->simulation_ended = 1, pthread_mutex_unlock(&data->locked), NULL);
		}
		if (data->philos_fulled == data->num_philo)
		{
			data->simulation_ended = 1;
			return (pthread_mutex_unlock(&data->locked), NULL);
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
	while (++i < data->num_philo) {
		if (pthread_join(data->philos[i].thread, NULL))
			return ;
		// printf("philo %d thread joined\n", i + 1);
	}
	if (pthread_join(data->monitoring, NULL))
		return ;
	// printf("monitoring thread joined\n");
}
