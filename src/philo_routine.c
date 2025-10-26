/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 19:40:00 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/26 22:07:07 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Safely read the last meal timestamp under the meal mutex.
 * @param ph Philosopher whose last_meal_time is requested.
 * @return The last_meal_time in milliseconds.
 */
static long	get_last_meal_time(t_philo *ph)
{
	long	val;

	pthread_mutex_lock(&ph->meal_mutex);
	val = ph->last_meal_time;
	pthread_mutex_unlock(&ph->meal_mutex);
	return (val);
}

/**
 * @brief Main loop for even-ID strategy with initial small stagger to reduce
 * 		contention.
 * @param ph Philosopher executing the routine.
 */
static void	handle_even(t_philo *ph)
{
	if (ph->id % 2 == 0)
		usleep(1000);
	while (!ph->args->simulation_finished)
	{
		print_state(ph, "is thinking");
		take_forks(ph);
		eat(ph);
		put_forks(ph);
		sleep_philo(ph);
	}
}

/**
 * @brief Main loop for odd-ID strategy with adaptive micro-delays to smooth
 * 		pacing.
 * @param ph Philosopher executing the routine.
 */
static void	handle_odd(t_philo *ph)
{
	while (!ph->args->simulation_finished)
	{
		print_state(ph, "is thinking");
		if (ph->args->time_to_eat < ph->args->time_to_sleep)
			usleep(250);
		else if (get_current_time() - get_last_meal_time(ph) > 50)
			sleep_until(ph->args, get_current_time() - 2
				+ ph->args->time_to_eat);
		take_forks(ph);
		eat(ph);
		put_forks(ph);
		sleep_philo(ph);
	}
}

/**
 * @brief Thread entry for a philosopher; chooses even/odd strategy by total
 * 		count.
 * @param ptr Opaque pointer to the philosopher.
 * @return NULL on normal termination when simulation_finished becomes true.
 */
void	*t_philo_routine(void *ptr)
{
	t_philo	*ph;

	ph = (t_philo *)ptr;
	if (ph->args->philo_num % 2 == 0)
		handle_even(ph);
	else
		handle_odd(ph);
	return (NULL);
}
