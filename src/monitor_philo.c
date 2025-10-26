/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_philo.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 22:21:11 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/26 22:01:52 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Terminate simulation when every philosopher reached the target meal
 * 		 count.
 * @param philos Array of philosophers being checked.
 * @param args Global arguments containing number_must_eat and flags.
 * @return 1 if all met the target and flags were set; 0 otherwise.
 */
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

/**
 * @brief Routine for the single-philosopher edge case until time_to_die
 * 		 elapses.
 * @param ptr Pointer to the sole philosopher.
 * @return NULL when the routine finishes after simulating fork take and death
 * 		timing.
 */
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
