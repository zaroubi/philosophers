/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: your_login <your_email@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/XX/XX XX:XX:XX by your_login       #+#    #+#             */
/*   Updated: 2025/08/21 06:41:18 by zakel-kh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_philosopher_death(t_data *data, int i)
{
	long	current_time;
	long	last_meal;
	long	time_since_meal;

	current_time = get_time_ms();
	pthread_mutex_lock(&data->philos[i].meals_mutex);
	last_meal = data->philos[i].last_meal_time;
	if (last_meal == 0)
		last_meal = data->start_time;
	time_since_meal = current_time - last_meal;
	pthread_mutex_unlock(&data->philos[i].meals_mutex);
	if (time_since_meal >= data->time_to_die)
	{
		set_death(data);
		print_status(&data->philos[i], MSG_DIED, 1);
		return (1);
	}
	return (0);
}

static int	check_all_ate_enough(t_data *data)
{
	int	i;
	int	finished_eating;

	if (data->meals_required <= 0)
		return (0);
	finished_eating = 0;
	i = 0;
	while (i < data->philo_count)
	{
		pthread_mutex_lock(&data->philos[i].meals_mutex);
		if (data->philos[i].meals_eaten >= data->meals_required)
			finished_eating++;
		pthread_mutex_unlock(&data->philos[i].meals_mutex);
		i++;
	}
	return (finished_eating == data->philo_count);
}

void	*monitor_routine(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	while (!check_all_started(data))
		precise_sleep(1);
	while (!check_death(data))
	{
		i = 0;
		while (i < data->philo_count && !check_death(data))
		{
			if (check_philosopher_death(data, i))
				return (NULL);
			i++;
		}
		if (check_all_ate_enough(data))
		{
			pthread_mutex_lock(&data->death_mutex);
			data->someone_died = 1;
			pthread_mutex_unlock(&data->death_mutex);
			return (NULL);
		}
		precise_sleep(1);
	}
	return (NULL);
}

void	set_death(t_data *data)
{
	pthread_mutex_lock(&data->death_mutex);
	data->someone_died = 1;
	pthread_mutex_unlock(&data->death_mutex);
}

int	check_death(t_data *data)
{
	int	is_dead;

	pthread_mutex_lock(&data->death_mutex);
	is_dead = data->someone_died;
	pthread_mutex_unlock(&data->death_mutex);
	return (is_dead);
}
