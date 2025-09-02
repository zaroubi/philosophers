/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: your_login <your_email@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/XX/XX XX:XX:XX by your_login       #+#    #+#             */
/*   Updated: 2025/08/21 07:28:10 by zakel-kh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	wait_for_start(t_data *data)
{
	while (!check_all_started(data))
		precise_sleep(1);
}

static void	init_philo_timing(t_philo *philo)
{
	pthread_mutex_lock(&philo->meals_mutex);
	philo->last_meal_time = philo->data->start_time;
	pthread_mutex_unlock(&philo->meals_mutex);
}

static void	stagger_start(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	if (data->philo_count > 1)
	{
		if (philo->id % 2)
			precise_sleep(1);
		else if (data->time_to_eat > 10)
			precise_sleep(data->time_to_eat / 10);
	}
}

static int	check_meal_completion(t_philo *philo)
{
	int	finished;

	if (philo->data->meals_required <= 0)
		return (0);
	pthread_mutex_lock(&philo->meals_mutex);
	finished = (philo->meals_eaten >= philo->data->meals_required);
	pthread_mutex_unlock(&philo->meals_mutex);
	return (finished);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	wait_for_start(philo->data);
	init_philo_timing(philo);
	stagger_start(philo);
	while (!check_death(philo->data))
	{
		if (!eat(philo))
			break ;
		if (check_meal_completion(philo))
			break ;
		if (!check_death(philo->data))
			sleep_and_think(philo);
	}
	return (NULL);
}
