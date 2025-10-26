/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_philo.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 22:21:11 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/26 19:25:18 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	finish_if_all_eaten(t_philo *philos, t_args *args)
{
	int	i;
	int	left;

	i = 0;
	while (i < args->philo_num)
	{
		pthread_mutex_lock(&philos[i].meal_mutex);
		left = args->number_must_eat - philos[i].meals_eaten;
		pthread_mutex_unlock(&philos[i].meal_mutex);
		if (left > 0)
			return (0);
		i++;
	}
	args->simulation_finished = 1;
	args->all_eaten = 1;
	return (1);
}

void	*handle_single_philo(void *ptr)
{
	t_philo	*ph;

	ph = (t_philo *)ptr;
	print_state(ph, "is thinking");
	pthread_mutex_lock(ph->left_fork);
	print_state(ph, "has taken a fork");
	sleep_until(ph->args, ph->args->time_to_die);
	pthread_mutex_unlock(ph->left_fork);
	return (NULL);
}
