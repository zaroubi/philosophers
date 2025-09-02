/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: your_login <your_email@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/XX/XX XX:XX:XX by your_login       #+#    #+#             */
/*   Updated: 2025/08/21 06:45:23 by zakel-kh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_atoi_strict(const char *str, int *result)
{
	long	num;
	int		i;

	num = 0;
	i = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+')
		i++;
	if (!str[i])
		return (1);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (1);
		num = num * 10 + (str[i++] - '0');
		if (num > INTMAX)
			return (1);
	}
	*result = (int)num;
	return (0);
}

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	precise_sleep(long ms)
{
	long	start_time;
	long	elapsed;
	long	remaining;

	start_time = get_time_ms();
	while (1)
	{
		elapsed = get_time_ms() - start_time;
		remaining = ms - elapsed;
		if (remaining <= 0)
			break ;
		if (remaining > 10)
			usleep(1000);
		else
			usleep(remaining * 1000);
	}
}

void	print_status(t_philo *philo, const char *status, int force)
{
	long	timestamp;

	pthread_mutex_lock(&philo->data->print_mutex);
	if (!check_death(philo->data) || force)
	{
		timestamp = get_time_ms() - philo->data->start_time;
		printf("%ld %d %s\n", timestamp, philo->id, status);
	}
	pthread_mutex_unlock(&philo->data->print_mutex);
}

int	error_exit(const char *msg)
{
	write(2, msg, strlen(msg));
	return (1);
}
