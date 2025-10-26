/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 19:14:07 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/26 18:56:13 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	sleep_until(t_args *args, long target_time_ms)
{
	long	now;
	long	wait_us;
	long	slice;

	now = get_current_time();
	while (now < target_time_ms)
	{
		if (args->simulation_finished)
			break ;
		wait_us = (target_time_ms - now) * 1000;
		if (wait_us <= 0)
			break ;
		if (wait_us > 250)
			slice = 250;
		else
			slice = wait_us;
		usleep(slice);
		now = get_current_time();
	}
}

/* Left-then-right works because left/right pointers are assigned asymmetrically
 */
void	take_forks(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_state(philo, "has taken a fork");
	pthread_mutex_lock(philo->right_fork);
	print_state(philo, "has taken a fork");
}

/* Meal time and count are guarded to avoid data races with the monitor */
void	eat(t_philo *philo)
{
	pthread_mutex_lock(&philo->meal_mutex);
	philo->last_meal_time = get_current_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_mutex);
	print_state(philo, "is eating");
	sleep_until(philo->args, get_current_time() + philo->args->time_to_eat);
}

void	put_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

void	sleep_philo(t_philo *philo)
{
	print_state(philo, "is sleeping");
	sleep_until(philo->args, get_current_time() + philo->args->time_to_sleep);
}
