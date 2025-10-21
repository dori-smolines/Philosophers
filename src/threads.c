/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smolines <smolines@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 16:00:46 by smolines          #+#    #+#             */
/*   Updated: 2024/11/21 17:45:57 by smolines         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	im_alive(t_philo *philos)
{
	pthread_mutex_lock(philos->die_mutex);
	if (philos->args->end_simulation == 0)
	{
		pthread_mutex_unlock(philos->die_mutex);
		return (0);
	}
	else
	{
		pthread_mutex_unlock(philos->die_mutex);
		return (1);
	}
}

void	*routine(void *philo)
{
	t_philo	*philos;

	philos = (t_philo *)philo;
	if (philos->args->nb_philo == 1)
	{
		print_mutex(philos, "has taken a fork", GREEN);
		ft_usleep (philos->args->time_dying);
		print_mutex(philos, "died", CYAN);
	}
	while (im_alive(philos) == 0)
	{
		if (philos->id % 2 == 0)
			routine_paire(philos);
		else
			routine_impaire(philos);
		print_mutex(philos, "is sleeping", CYAN);
		ft_usleep (philos->args->time_sleeping);
		if (philos->args->nb_philo % 2 != 0)
			ft_usleep (philos->args->time_eating);
		print_mutex(philos, "is thinking", RED);
	}
	return (NULL);
}

void	*routine_monitor(void *philo)
{
	t_philo	*philos;

	philos = (t_philo *)philo;
	while (1)
	{
		if ((verif_death(philos, philos[0].args->nb_philo) == 1)
			|| (philo_all_ate(philos) == 1))
			break ;
	}
	return (philo);
}

int	create_philo(t_philo *philos, t_arg *args)
{
	int			i;
	pthread_t	monitor;

	i = 0;
	if (pthread_create(&monitor, NULL, &routine_monitor, philos) != 0)
		return (error(5), 1);
	while (i < args->nb_philo)
	{
		philos[i].thread = malloc(sizeof(pthread_t));
		if (philos[i].thread == NULL)
			return (-1);
		if (pthread_create(philos[i].thread, NULL, &routine, &philos[i]) != 0)
			return (-1);
		i++;
	}
	if (pthread_join(monitor, NULL) != 0)
		return (-1);
	i = 0;
	while (i < args->nb_philo)
	{
		if (pthread_join(*(philos[i].thread), NULL) != 0)
			return (-1);
		i++;
	}
	return (0);
}
