/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: your_login <your_email@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/XX/XX XX:XX:XX by your_login       #+#    #+#             */
/*   Updated: 2025/08/21 06:48:42 by zakel-kh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	destroy_mutexes(t_data *data)
{
	int	i;

	if (data->forks)
	{
		i = 0;
		while (i < data->philo_count)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
	}
	if (data->philos)
	{
		i = 0;
		while (i < data->philo_count)
		{
			pthread_mutex_destroy(&data->philos[i].meals_mutex);
			i++;
		}
	}
	pthread_mutex_destroy(&data->death_mutex);
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->start_mutex);
}

void	cleanup_simulation(t_data *data)
{
	destroy_mutexes(data);
	if (data->forks)
		free(data->forks);
	if (data->philos)
		free(data->philos);
}

int	check_all_started(t_data *data)
{
	int	started;

	pthread_mutex_lock(&data->start_mutex);
	started = data->all_started;
	pthread_mutex_unlock(&data->start_mutex);
	return (started);
}

void	set_all_started(t_data *data)
{
	pthread_mutex_lock(&data->start_mutex);
	data->all_started = 1;
	pthread_mutex_unlock(&data->start_mutex);
}

void	func(long elapsed, long sleep_start, t_philo *philo)
{
	long	remaining;

	while (1)
	{
		elapsed = get_time_ms() - sleep_start;
		if (elapsed >= philo->data->time_to_eat)
			break ;
		if (check_death(philo->data))
			break ;
		remaining = philo->data->time_to_eat - elapsed;
		if (remaining > 5)
			precise_sleep(1);
		else
			precise_sleep(remaining);
	}
}
