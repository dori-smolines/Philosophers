/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smolines <smolines@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 11:02:11 by smolines          #+#    #+#             */
/*   Updated: 2024/11/21 22:11:32 by smolines         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# include <string.h>
# include <stddef.h>
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <ctype.h>
# include <stdarg.h>
# include <limits.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <sys/time.h>
# include <errno.h> 
# include <pthread.h> 
// Color definition
# define DEFAULT	"\033[0m"
# define RED		"\033[1;31m"
# define GREEN		"\033[1;32m"
# define YELLOW		"\e[1;33m"
# define BLUE		"\033[1;34m"
# define PINK		"\033[1;35m"
# define CYAN		"\033[1;36m"
# define WHITE		"\033[1;37m"

typedef struct s_arg
{
	int				nb_philo;
	int				time_dying;
	int				time_eating;
	int				time_sleeping;
	int				nb_meals;
	int				end_simulation;
	time_t			start_simu;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	die_mutex;
	pthread_mutex_t	meal_mutex;
}	t_arg;

typedef struct s_philo
{
	long			id;
	long			nb_meal_eaten;
	long			last_meal;
	int				die;
	t_arg			*args;
	pthread_t		*thread;
	pthread_mutex_t	*own_fork;
	pthread_mutex_t	*other_fork;
	int				is_eating;
	pthread_mutex_t	*print_mutex;
	pthread_mutex_t	*die_mutex;
	pthread_mutex_t	*meal_mutex;
}	t_philo;

// Libft
int				ft_atol(char *nptr);

//parsing
int				parsing_arg(char **argv, t_arg *args);

//utils
int				print_mutex(t_philo *philos, char *message, char *couleur);
time_t			get_time(void);
int				ft_usleep(size_t milliseconds);

//init
pthread_mutex_t	*create_forks(t_arg *args);
t_philo			*allocate_philos(int nb_philo);
void			init_philo_att(t_philo *philos, pthread_mutex_t *forks,
					t_arg *args);
t_philo			*init_philos(pthread_mutex_t *forks, t_arg *args);

//error
int				error(int type_error);

//threads
int				create_philo(t_philo *philos, t_arg *args);
void			*routine(void *philos);
void			*routine_monitor(void *philo);

//free
void			free_all(pthread_mutex_t *forks, t_philo *philos, t_arg *args);

//monitor
int				verif_death_one(t_philo *philos);
int				verif_death(t_philo *philos, int nb_philos);
int				philo_all_ate(t_philo *philos);

// routine
int				verif_oneisdead(t_philo *philos);
void			*routine_paire(t_philo *philos);
void			*routine_impaire(t_philo *philos);

#endif
