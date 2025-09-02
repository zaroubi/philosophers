/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: your_login <your_email@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/XX/XX XX:XX:XX by your_login       #+#    #+#             */
/*   Updated: 2025/08/21 06:39:40 by zakel-kh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	start_simulation(t_data *data)
{
	int			i;
	pthread_t	monitor;

	i = 0;
	while (i < data->philo_count)
	{
		if (pthread_create(&data->philos[i].thread, NULL,
				philo_routine, &data->philos[i]))
			return (error_exit(ERR_THREAD));
		i++;
	}
	data->start_time = get_time_ms();
	set_all_started(data);
	if (pthread_create(&monitor, NULL, monitor_routine, data))
		return (error_exit(ERR_THREAD));
	i = 0;
	while (i < data->philo_count)
		pthread_join(data->philos[i++].thread, NULL);
	pthread_join(monitor, NULL);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 5 && argc != 6)
		return (error_exit(ERR_ARGS));
	if (init_data(&data, argc, argv))
		return (1);
	if (init_mutexes(&data))
	{
		cleanup_simulation(&data);
		return (1);
	}
	if (init_philosophers(&data))
	{
		cleanup_simulation(&data);
		return (1);
	}
	start_simulation(&data);
	cleanup_simulation(&data);
	return (0);
}
