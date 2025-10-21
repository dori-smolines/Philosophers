/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smolines <smolines@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 15:01:53 by smolines          #+#    #+#             */
/*   Updated: 2024/11/21 14:48:24 by smolines         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	print_mutex(t_philo *philos, char *message, char *couleur)
{
	size_t	timet;

	pthread_mutex_lock(philos->die_mutex);
	if (philos->args->end_simulation != 1)
	{
		pthread_mutex_unlock(philos->die_mutex);
		pthread_mutex_lock(philos->print_mutex);
		timet = get_time() - philos->args->start_simu;
		printf("%s%ld %zu %s\n"DEFAULT, couleur, timet, philos->id, message);
		pthread_mutex_unlock(philos->print_mutex);
	}
	else
		pthread_mutex_unlock(philos->die_mutex);
	return (0);
}

// get tme of day and convert it in microseconds
time_t	get_time(void)
{
	struct timeval	current_time;

	if (gettimeofday(&current_time, NULL) < 0)
		return (-1);
	return (current_time.tv_sec * 1000 + current_time.tv_usec / 1000);
}

int	ft_usleep(size_t milliseconds)
{
	size_t	debut;

	debut = get_time();
	while (get_time() - debut < milliseconds)
		usleep(500);
	return (0);
}
