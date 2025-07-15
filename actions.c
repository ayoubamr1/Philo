/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 18:16:40 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/15 12:37:40 by ayameur          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	simulation_ended(t_philos *philo)
{
	pthread_mutex_lock(&philo->data->locked);
	if (philo->data->simulation_ended == 1)
	{
		pthread_mutex_unlock(&philo->data->locked);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->locked);
	return (0);
}

void	is_eating(t_philos *philo)
{
	// printf("Monitor: Philosopher %d — time: %ld, date_to_dead: %ld\n",
    //     philo->id, get_time(), philo->date_to_dead);
	ft_forks(philo, PICK_UP);
	pthread_mutex_lock(&philo->data->locked);
	// printf("date of dead updated = %ld\n", philo->date_to_dead);
	philo->date_to_dead = get_time() + philo->data->t_to_die;
	philo->meals++;
	// printf("meals updated = %ld\n", philo->meals);
	pthread_mutex_unlock(&philo->data->locked);
	print_actions(philo, philo->id, EATING);
	// if (simulation_ended(philo))
	// 	return ;
	ft_usleep(philo, philo->data->t_to_eat);
	ft_forks(philo, PUT_DOWN);
}

void	print_actions(t_philos *philo, int id_philo, char *action)
{
	long	remaining;
	
	if (simulation_ended(philo))
		return ;
	remaining = get_time() - philo->data->start_time;
	// if (philo->data->simulation_ended == 1)
	// {
	// 	printf("%ld\t %d %s\n", get_time() - philo->data->start_time, philo->id, action);
	// 	pthread_mutex_unlock(&philo->data->write);
	// 	pthread_mutex_unlock(&philo->data->locked);
	// 	return ;
	// }
	// pthread_mutex_lock(&philo->data->locked);
	// if (philo->data->simulation_ended == 1)
	// {
	// 	// printf("%ld\t %d %s\n", get_time() - philo->data->start_time, philo->id, action);
	// 	pthread_mutex_unlock(&philo->data->locked);
	// 	return ;
	// }
	// pthread_mutex_unlock(&philo->data->locked);
	
	pthread_mutex_lock(&philo->data->write);
	printf("%ld\t %d %s\n", remaining, philo->id, action);
	pthread_mutex_unlock(&philo->data->write);
	// printf("%ld\t %d %s\n", remaining, philo->id, action);
}

void	ft_forks(t_philos *philo, char *state)
{
	if (!ft_strcmp(state ,PICK_UP))
	{	
		if (philo->data->num_philo == 1)
		{
			pthread_mutex_lock(&philo->left_fork->mutex_fork);
			print_actions(philo, philo->id, PICK_UP);
			ft_usleep(philo, philo->data->t_to_die);
		}
		else
		{
				pthread_mutex_lock(&philo->left_fork->mutex_fork);
				print_actions(philo, philo->id, PICK_UP);
				pthread_mutex_lock(&philo->right_fork->mutex_fork);
				print_actions(philo, philo->id, PICK_UP);
		}
	}
	else if (!ft_strcmp(state, PUT_DOWN))
	{
		pthread_mutex_unlock(&philo->left_fork->mutex_fork);
		pthread_mutex_unlock(&philo->right_fork->mutex_fork);
	}
}
