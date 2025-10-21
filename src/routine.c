/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smolines <smolines@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 17:34:05 by smolines          #+#    #+#             */
/*   Updated: 2024/11/21 10:38:54 by smolines         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	verif_oneisdead(t_philo *philos)
{
	pthread_mutex_lock(philos->die_mutex);
	if (philos[0].args->end_simulation == 1)
	{
		pthread_mutex_unlock(philos->die_mutex);
		return (1);
	}
	pthread_mutex_unlock(philos->die_mutex);
	return (0);
}

void	*routine_paire(t_philo *philos)
{
	ft_usleep (1);
	pthread_mutex_lock(philos->own_fork);
	print_mutex(philos, "has taken a fork", GREEN);
	pthread_mutex_lock(philos->other_fork);
	print_mutex(philos, "has taken a fork", GREEN);
	philos->is_eating = 1;
	pthread_mutex_lock(philos->meal_mutex);
	print_mutex(philos, "is eating", YELLOW);
	philos->nb_meal_eaten += 1;
	philos->last_meal = get_time();
	pthread_mutex_unlock(philos->meal_mutex);
	philos->is_eating = 0;
	ft_usleep (philos->args->time_eating);
	pthread_mutex_unlock(philos->other_fork);
	pthread_mutex_unlock(philos->own_fork);
	return (philos);
}

void	*routine_impaire(t_philo *philos)
{
	pthread_mutex_lock(philos->other_fork);
	print_mutex(philos, "has taken a fork", GREEN);
	pthread_mutex_lock(philos->own_fork);
	print_mutex(philos, "has taken a fork", GREEN);
	philos->is_eating = 1;
	pthread_mutex_lock(philos->meal_mutex);
	print_mutex(philos, "is eating", YELLOW);
	philos->nb_meal_eaten += 1;
	philos->last_meal = get_time();
	pthread_mutex_unlock(philos->meal_mutex);
	philos->is_eating = 0;
	ft_usleep (philos->args->time_eating);
	pthread_mutex_unlock(philos->own_fork);
	pthread_mutex_unlock(philos->other_fork);
	return (philos);
}
