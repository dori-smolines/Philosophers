/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smolines <smolines@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 15:01:53 by smolines          #+#    #+#             */
/*   Updated: 2024/11/25 10:50:08 by smolines         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

pthread_mutex_t	*create_forks(t_arg *args)
{
	pthread_mutex_t	*forks;
	int				i;

	i = 0;
	forks = malloc(sizeof(pthread_mutex_t) * args->nb_philo);
	if (!forks)
		return (NULL);
	while (i < args->nb_philo)
	{
		pthread_mutex_init(&forks[i], NULL);
		i++;
	}
	return (forks);
}

t_philo	*allocate_philos(int nb_philo)
{
	t_philo	*philos;

	philos = (t_philo *)malloc(sizeof(t_philo) * nb_philo);
	if (philos == NULL)
		return (NULL);
	return (philos);
}

void	init_philo_att(t_philo *philos, pthread_mutex_t *forks, t_arg *args)
{
	int	i;

	i = 0;
	while (i < args->nb_philo)
	{
		philos[i].id = i + 1;
		philos[i].nb_meal_eaten = 0;
		philos[i].last_meal = get_time();
		philos[i].die = 0;
		philos[i].is_eating = 0;
		philos[i].args = args;
		philos[i].own_fork = &forks[i];
		philos[i].print_mutex = &args->print_mutex;
		philos[i].die_mutex = &args->die_mutex;
		philos[i].meal_mutex = &args->meal_mutex;
		if (i == args->nb_philo - 1)
			philos[i].other_fork = &forks[0];
		else
		philos[i].other_fork = &forks[i + 1];
	i++;
	}
}

t_philo	*init_philos(pthread_mutex_t *forks, t_arg *args)
{
	t_philo	*philos;

	philos = allocate_philos(args->nb_philo);
	if (philos == NULL)
		return (NULL);
	pthread_mutex_init(&args->print_mutex, NULL);
	pthread_mutex_init(&args->die_mutex, NULL);
	pthread_mutex_init(&args->meal_mutex, NULL);
	init_philo_att(philos, forks, args);
	return (philos);
}
