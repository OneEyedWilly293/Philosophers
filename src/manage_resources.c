/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_resources.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 22:26:56 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/26 19:08:26 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	destroy_fork_mutexes(t_args *args, int fork_count)
{
	int	i;

	i = 0;
	while (i < fork_count)
	{
		pthread_mutex_destroy(&args->forks[i]);
		i++;
	}
}

void	cleanup_on_philo_failure(t_args *args)
{
	destroy_fork_mutexes(args, args->philo_num);
	pthread_mutex_destroy(&args->print_mutex);
	free(args->forks);
	print_error("failed to allocation memory for philos");
}

void	cleanup_on_meal_failure(t_args *a, t_philo *p, int meal_count)
{
	int	i;

	i = 0;
	while (i < a->philo_num)
	{
		pthread_mutex_destroy(&a->forks[i]);
		if (i < meal_count)
			pthread_mutex_destroy(&p[i].meal_mutex);
		i++;
	}
	pthread_mutex_destroy(&a->print_mutex);
	free(p);
	free(a->forks);
	print_error("failed to initialize meal mutex");
}

void	cleanup_on_thread_failure(t_args *a, t_philo *p, int started)
{
	int	i;

	i = 0;
	a->simulation_finished = 1;
	while (i < started)
	{
		pthread_join(p[i].thread, NULL);
		i++;
	}
	i = 0;
	while (i < a->philo_num)
	{
		pthread_mutex_destroy(&a->forks[i]);
		pthread_mutex_destroy(&p[i].meal_mutex);
		i++;
	}
	pthread_mutex_destroy(&a->print_mutex);
	free(a->forks);
	free(p);
	print_error("failed to create philos thread");
}

void	cleanup_resources(t_args *a, t_philo *p)
{
	int	i;

	i = 0;
	while (i < a->philo_num)
	{
		pthread_join(p[i].thread, NULL);
		i++;
	}
	i = 0;
	while (i < a->philo_num)
	{
		pthread_mutex_destroy(&a->forks[i]);
		pthread_mutex_destroy(&p[i].meal_mutex);
		i++;
	}
	pthread_mutex_destroy(&a->print_mutex);
	free(a->forks);
	free(p);
}
