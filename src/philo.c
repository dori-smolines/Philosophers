/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smolines <smolines@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/17 14:52:00 by smolines          #+#    #+#             */
/*   Updated: 2024/11/21 22:04:10 by smolines         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_arg(char **argv)
{
	if (ft_atol(argv[1]) <= 0 || ft_atol(argv[1]) > 200)
		return (-1);
	if (ft_atol(argv[2]) <= 0 || ft_atol(argv[3]) <= 0 || ft_atol(argv[4]) <= 0)
		return (-1);
	if (argv[5] && ft_atol(argv[5]) <= 0)
		return (-1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_philo			*philos;
	pthread_mutex_t	*forks;
	t_arg			args;

	if ((argc != 5) && (argc != 6))
		return (printf("bad number of arguments\n"));
	if (check_arg(argv) == -1)
		return (printf("invalid value\n"));
	if (parsing_arg(argv, &args) == -1)
		return (-1);
	forks = create_forks(&args);
	if (!forks)
		return (-1);
	philos = init_philos(forks, &args);
	if (create_philo(philos, &args) == -1)
	{
		printf("thread creation failed!\n");
		free(forks);
		free(philos);
		return (-1);
	}
	free_all(forks, philos, &args);
	return (0);
}
