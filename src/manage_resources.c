/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_resources.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 22:26:56 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/26 22:00:43 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Destroy a prefix of fork mutexes safely.
 * @param args Global arguments containing the fork mutex array.
 * @param fork_count Destroy mutexes in range [0, fork_count).
 */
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

/**
 * @brief Cleanup resources after philosopher array allocation failure.
 * @param args Global arguments to free/destroy.
 * @post All fork and print mutexes destroyed; fork array freed; error printed.
 */
void	cleanup_on_philo_failure(t_args *args)
{
	destroy_fork_mutexes(args, args->philo_num);
	pthread_mutex_destroy(&args->print_mutex);
	free(args->forks);
	print_error("failed to allocation memory for philos");
}

/**
 * @brief Cleanup after per-philosopher meal mutex initialization fails
 * 		 mid-loop.
 * @param a Global arguments with forks and print mutex.
 * @param p Partially initialized philosopher array.
 * @param meal_count Number of successfully initialized meal mutexes.
 */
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

/**
 * @brief Cleanup after failing to create a philosopher thread.
 * @param a Global arguments; simulation_finished is set to stop others.
 * @param p Philosopher array; already started threads are joined.
 * @param started Count of threads created successfully before the failure.
 */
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

/**
 * @brief Normal shutdown: join all threads, destroy mutexes, and free memory.
 * @param a Global arguments with mutexes and counts.
 * @param p Philosopher array to join and destroy.
 */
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
