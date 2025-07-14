/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 11:49:51 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/14 15:06:27 by ayameur          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	ft_atoi(const char *str)
{
	int					i;
	int					signe;
	unsigned long		res;

	signe = 1;
	res = 0;
	i = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			signe *= -1;
		i++;
	}
	if (!str[i] || signe == -1)
		return (-1);
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + (str[i] - 48);
		if (res > INT_MAX)
			return (-1);
		i++;
	}
	if (str[i])
		return (-1);
	return (res * signe);
}

void	ft_putstr_fd(char *s, int fd)
{
	int	i;
	
	i = 0;
	while (s[i])
	{
		write(fd, &s[i], 1);
		i++;
	}
}

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && (*s1 == *s2))
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

size_t	get_time()
{
	struct timeval time;
	// long	current_time;
	
	gettimeofday(&time, NULL);
	// current_time =  (time.tv_sec * 1000) + (time.tv_usec / 1000);
	// return (current_time - philo->data->start_time);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

int	ft_usleep(t_philos *philo, size_t time)
{
	size_t	start;

	start = get_time();
	while ((get_time() - start) < time)
	{
		// pthread_mutex_lock(&philo->data->locked);
		// if (philo->data->simulation_ended == 1)
		// {
		// 	if (philo->data->t_to_sleep > 1000)
		// 	{
		// 		pthread_mutex_unlock(&philo->data->locked);
		// 		usleep(100);
		// 		break ;
		// 	}
		// 	pthread_mutex_unlock(&philo->data->locked);
		// 	break ;
		// }
		// pthread_mutex_unlock(&philo->data->locked);
		usleep(100);
	}
	return (0);
}


