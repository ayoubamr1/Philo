/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 19:54:39 by ayameur           #+#    #+#             */
/*   Updated: 2025/07/15 11:58:20 by ayameur          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int main(int ac, char **av)
{
	t_data	data;
	
	if (ac != 5 && ac != 6)
		return (ft_putstr_fd("invalid input\n", 2), 1);
	if (!parse_input(&data, av))
		return (ft_putstr_fd("invalid input\n", 2), 1);
	initialized_data(&data);
	philos(&data);
	clean(&data);
	return (0);
}
