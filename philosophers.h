/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:51:55 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/17 09:54:16 by ayameur          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <pthread.h>
# include <limits.h>
# include <sys/time.h>

# define EATING "is eating"
# define SLEEPING "is sleeping"
# define THINKING "is thinking"
# define PICK_UP  "has taken a fork"
# define PUT_DOWN "has releas the fork"
# define DEAD "died"

typedef struct s_data	t_data;

typedef struct s_forks
{
	int				fork_id;
	pthread_mutex_t	mutex_fork;
}	t_forks;

typedef struct s_philos
{
	pthread_t	thread;
	int			id;
	long		meals;
	size_t		date_to_dead;
	t_forks		*left_fork;
	t_forks		*right_fork;
	t_data		*data;
}	t_philos;

typedef struct s_data
{
	long			num_philo;
	long			t_to_eat;
	long			t_to_sleep;
	long			t_to_die;
	long			max_meals;
	long			start_time;
	long			philos_fulled;
	int				simulation_ended;
	pthread_t		monitoring;
	pthread_mutex_t	locked;
	pthread_mutex_t	write;
	t_philos		*philos;
	t_forks			*forks;
}	t_data;

int		ft_atoi(const char *str);
void	ft_putstr_fd(char *s, int fd);
size_t	get_time(void);
int		ft_usleep(t_philos *philo, size_t time);
int		ft_strcmp(const char *s1, const char *s2);

int		parse_input(t_data *program, char **av);
int		check_if_num(char **av);

int		initialized_data(t_data *data);
void	philos(t_data *data);
void	is_eating(t_philos *philo);
void	ft_forks(t_philos *philo, char *state);
void	print_actions(t_philos *philo, int id_philo, char *action);

int		simulation_ended(t_philos *philo);
void	clean(t_data *data);
void	cleanup_mutex(t_data *data, int until);

#endif
