/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smolines <smolines@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/17 15:01:55 by smolines          #+#    #+#             */
/*   Updated: 2024/11/21 17:56:58 by smolines         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// verifier le nombre d'arguments : 4 ou 5

int	parsing_arg(char **argv, t_arg *args)
{
	args->nb_philo = ft_atol (argv[1]);
	args->time_dying = ft_atol (argv[2]);
	args->time_eating = ft_atol (argv[3]);
	args->time_sleeping = ft_atol (argv[4]);
	args->start_simu = get_time();
	args->end_simulation = 0;
	if (argv[5])
		args->nb_meals = ft_atol(argv[5]);
	else
		args->nb_meals = -1;
	if (pthread_mutex_init(&args->print_mutex, NULL) != 0
		|| pthread_mutex_init(&args->die_mutex, NULL) != 0
		|| pthread_mutex_init(&args->meal_mutex, NULL) != 0)
	{
		printf("mutex_init failed!\n");
		return (-1);
	}
	return (0);
}
