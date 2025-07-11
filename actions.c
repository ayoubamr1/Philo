/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 18:16:40 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/11 19:51:26 by ayameur          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	is_eating(t_philos *philo)
{
	// printf("Monitor: Philosopher %d — time: %ld, date_to_dead: %ld\n",
    //     philo->id, get_time(), philo->date_to_dead);
	ft_forks(philo, PICK_UP);
	pthread_mutex_lock(&philo->data->locked);
	philo->date_to_dead = get_time() + philo->data->t_to_die;
	// printf("date of dead updated = %ld\n", philo->date_to_dead);
	philo->meals++;
	// printf("meals updated = %ld\n", philo->meals);
	pthread_mutex_unlock(&philo->data->locked);
	print_actions(philo, philo->id, EATING);
	ft_usleep(philo->data->t_to_eat);
	ft_forks(philo, PUT_DOWN);
}

void	print_actions(t_philos *philo, int id_philo, char *action)
{
	pthread_mutex_lock(&philo->data->write);
	printf("%ld\t %d %s\n", get_time() - philo->data->start_time, philo->id, action);
	pthread_mutex_unlock(&philo->data->write);
}

void	ft_forks(t_philos *philo, char *state)
{
	if (!ft_strcmp(state ,PICK_UP))
	{	
		if (philo->data->num_philo == 1)
		{
			pthread_mutex_lock(&philo->left_fork->mutex_fork);
			print_actions(philo, philo->id, PICK_UP);
			ft_usleep(philo->data->t_to_die);
		}
		else
		{
			// pthread_mutex_t *first_fork, *second_fork;
			
			// // If you have fork IDs, use them; otherwise use the philosopher's ID
			// if (philo->id % 2 == 0)
			// {
			// 	// Even philosophers: left fork first
			// 	first_fork = &philo->left_fork->mutex_fork;
			// 	second_fork = &philo->right_fork->mutex_fork;
			// }
			if (philo->id == philo->data->num_philo)
			{
				pthread_mutex_lock(&philo->left_fork->mutex_fork);
				print_actions(philo, philo->id, PICK_UP);
				pthread_mutex_lock(&philo->right_fork->mutex_fork);
				print_actions(philo, philo->id, PICK_UP);
			}
			else
			{	
				pthread_mutex_lock(&philo->right_fork->mutex_fork);
				print_actions(philo, philo->id, PICK_UP);
				pthread_mutex_lock(&philo->left_fork->mutex_fork);
				print_actions(philo, philo->id, PICK_UP);
			}
		}
	}
	else if (!ft_strcmp(state, PUT_DOWN))
	{
		pthread_mutex_unlock(&philo->left_fork->mutex_fork);
		pthread_mutex_unlock(&philo->right_fork->mutex_fork);
	}
}
