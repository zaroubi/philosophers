/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: your_login <your_email@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/XX/XX XX:XX:XX by your_login       #+#    #+#             */
/*   Updated: 2025/08/21 07:30:01 by zakel-kh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <string.h>

# define ERR_ARGS "Invalid iput arguments\n"
# define ERR_INPUT "Invalid input parameters\n"
# define ERR_MALLOC "Memory allocation failed\n"
# define ERR_MUTEX "Mutex initialization failed\n"
# define ERR_THREAD "Thread creation failed\n"
# define INTMAX 2147483647
# define MSG_FORK "has taken a fork"
# define MSG_EAT "is eating"
# define MSG_SLEEP "is sleeping"
# define MSG_THINK "is thinking"
# define MSG_DIED "died"

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	long			last_meal_time;
	int				meals_eaten;
	pthread_mutex_t	meals_mutex;
	t_data			*data;
}	t_philo;

typedef struct s_data
{
	int				philo_count;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				meals_required;
	int				someone_died;
	pthread_mutex_t	*forks;
	pthread_mutex_t	death_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	start_mutex;
	t_philo			*philos;
	long			start_time;
	int				all_started;
}	t_data;

/* init.c */
int		init_data(t_data *data, int argc, char **argv);
int		init_mutexes(t_data *data);
int		init_philosophers(t_data *data);

/* utils.c */
int		ft_atoi_strict(const char *str, int *result);
long	get_time_ms(void);
void	precise_sleep(long ms);
void	print_status(t_philo *philo, const char *status, int force);
int		error_exit(const char *msg);

/* monitor.c */
void	*monitor_routine(void *arg);
int		check_death(t_data *data);
void	set_death(t_data *data);

/* philosopher.c */
void	*philo_routine(void *arg);

/* philo_actions.c*/

/* philo_actions.c */
int		eat(t_philo *philo);
void	sleep_and_think(t_philo *philo);

/* start synchronization functions */
int		check_all_started(t_data *data);
void	set_all_started(t_data *data);

/* cleanup.c */
void	cleanup_simulation(t_data *data);
void	func(long elapsed, long sleep_start, t_philo *philo);
#endif
