/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smolines <smolines@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 17:05:30 by smolines          #+#    #+#             */
/*   Updated: 2024/11/19 17:43:37 by smolines         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// verifie si le philo est mort
int	verif_death_one(t_philo *philos)
{
	pthread_mutex_lock(philos->meal_mutex);
	if (((get_time() - philos->last_meal) >= philos->args->time_dying)
		&& (philos->is_eating == 0))
	{
		print_mutex(philos, "died", CYAN);
		pthread_mutex_unlock(philos->meal_mutex);
		return (1);
	}
	pthread_mutex_unlock(philos->meal_mutex);
	return (0);
}

// verifie en boucle si un des philos est mort

int	verif_death(t_philo *philos, int nb_philos)
{
	int	i;

	i = 0;
	while (i < nb_philos)
	{
		if (verif_death_one(&philos[i]) == 1)
		{
			pthread_mutex_lock(philos[0].die_mutex);
			philos[i].args->end_simulation = 1;
			pthread_mutex_unlock(philos[0].die_mutex);
			return (1);
		}
	i++;
	}
	return (0);
}

//vérifie que chaque philo a au moins mangé le nb_meal
int	philo_all_ate(t_philo *philos)
{
	int	i;
	int	total_meal;

	i = 0;
	total_meal = 0;
	if (philos[0].args->nb_meals < 0)
		return (0);
	while (i < philos[0].args->nb_philo)
	{
		pthread_mutex_lock(philos[i].meal_mutex);
		if (philos[i].nb_meal_eaten >= philos[0].args->nb_meals)
			total_meal += 1;
		pthread_mutex_unlock(philos[i].meal_mutex);
			i++;
	}
	if (total_meal == philos[0].args->nb_philo)
	{
		pthread_mutex_lock(philos[0].die_mutex);
		philos[0].args->end_simulation = 1;
		pthread_mutex_unlock(philos[0].die_mutex);
		return (1);
	}
	return (0);
}
