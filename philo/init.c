/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: your_login <your_email@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/XX/XX XX:XX:XX by your_login       #+#    #+#             */
/*   Updated: 2025/08/21 06:38:21 by zakel-kh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	validate_input(int argc, char **argv, t_data *data)
{
	if (ft_atoi_strict(argv[1], &data->philo_count) || data->philo_count < 1)
		return (error_exit(ERR_INPUT));
	if (ft_atoi_strict(argv[2], &data->time_to_die) || data->time_to_die < 0)
		return (error_exit(ERR_INPUT));
	if (ft_atoi_strict(argv[3], &data->time_to_eat) || data->time_to_eat < 0)
		return (error_exit(ERR_INPUT));
	if (ft_atoi_strict(argv[4], &data->time_to_sleep)
		|| data->time_to_sleep < 0)
		return (error_exit(ERR_INPUT));
	if (argc == 6)
	{
		if (ft_atoi_strict(argv[5], &data->meals_required)
			|| data->meals_required <= 0)
			return (error_exit(ERR_INPUT));
	}
	else
		data->meals_required = -1;
	return (0);
}

int	init_data(t_data *data, int argc, char **argv)
{
	memset(data, 0, sizeof(t_data));
	if (validate_input(argc, argv, data))
		return (1);
	data->someone_died = 0;
	data->all_started = 0;
	data->start_time = 0;
	return (0);
}

int	init_mutexes(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->philo_count);
	if (!data->forks)
		return (error_exit(ERR_MALLOC));
	if (pthread_mutex_init(&data->death_mutex, NULL))
		return (error_exit(ERR_MUTEX));
	if (pthread_mutex_init(&data->print_mutex, NULL))
		return (error_exit(ERR_MUTEX));
	if (pthread_mutex_init(&data->start_mutex, NULL))
		return (error_exit(ERR_MUTEX));
	i = 0;
	while (i < data->philo_count)
	{
		if (pthread_mutex_init(&data->forks[i], NULL))
			return (error_exit(ERR_MUTEX));
		i++;
	}
	return (0);
}

int	init_philosophers(t_data *data)
{
	int	i;

	data->philos = malloc(sizeof(t_philo) * data->philo_count);
	if (!data->philos)
		return (error_exit(ERR_MALLOC));
	i = 0;
	while (i < data->philo_count)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal_time = 0;
		data->philos[i].data = data;
		if (pthread_mutex_init(&data->philos[i].meals_mutex, NULL))
			return (error_exit(ERR_MUTEX));
		data->philos[i].left_fork = &data->forks[i];
		data->philos[i].right_fork = &data->forks[(i + 1) % data->philo_count];
		i++;
	}
	return (0);
}
