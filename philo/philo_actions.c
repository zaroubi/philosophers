/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: your_login <your_email@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/XX/XX XX:XX:XX by your_login       #+#    #+#             */
/*   Updated: 2025/08/21 07:28:37 by zakel-kh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	separate_acquire_forks(t_philo *philo,
	pthread_mutex_t *first, pthread_mutex_t *second)
{
	pthread_mutex_lock(first);
	if (check_death(philo->data))
	{
		pthread_mutex_unlock(first);
		return (0);
	}
	print_status(philo, MSG_FORK, 0);
	if (philo->data->philo_count == 1)
	{
		pthread_mutex_unlock(first);
		return (0);
	}
	pthread_mutex_lock(second);
	if (check_death(philo->data))
	{
		pthread_mutex_unlock(second);
		pthread_mutex_unlock(first);
		return (0);
	}
	print_status(philo, MSG_FORK, 0);
	return (1);
}

static int	acquire_forks(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (check_death(philo->data))
		return (0);
	if (philo->left_fork > philo->right_fork)
	{
		first = philo->right_fork;
		second = philo->left_fork;
	}
	else
	{
		first = philo->left_fork;
		second = philo->right_fork;
	}
	return (separate_acquire_forks(philo, first, second));
}

static void	release_forks(t_philo *philo)
{
	if (philo->left_fork > philo->right_fork)
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
	}
	else
	{
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
	}
}

int	eat(t_philo *philo)
{
	long	curr_time;
	long	sleep_start;
	long	elapsed;

	elapsed = 0;
	if (!acquire_forks(philo))
		return (0);
	curr_time = get_time_ms();
	pthread_mutex_lock(&philo->meals_mutex);
	philo->last_meal_time = curr_time;
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meals_mutex);
	print_status(philo, MSG_EAT, 0);
	sleep_start = get_time_ms();
	func(elapsed, sleep_start, philo);
	release_forks(philo);
	return (1);
}

void	sleep_and_think(t_philo *philo)
{
	print_status(philo, MSG_SLEEP, 0);
	precise_sleep(philo->data->time_to_sleep);
	print_status(philo, MSG_THINK, 0);
	if (philo->data->philo_count % 2 && philo->data->time_to_eat > 10)
		precise_sleep(philo->data->time_to_eat / 10);
}
