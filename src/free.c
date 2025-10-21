/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smolines <smolines@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 17:11:09 by smolines          #+#    #+#             */
/*   Updated: 2024/11/21 13:59:19 by smolines         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	free_all(pthread_mutex_t *forks, t_philo *philos, t_arg *args)
{
	int	i;

	i = 0;
	while (i < args->nb_philo)
	{
		pthread_mutex_destroy(&forks[i]);
		i++;
	}
	free(forks);
	pthread_mutex_destroy(&args->print_mutex);
	pthread_mutex_destroy(&args->die_mutex);
	pthread_mutex_destroy(&args->meal_mutex);
	i = 0;
	while (i < args->nb_philo)
	{
		free(philos[i].thread);
		i++;
	}
	free(philos);
}
