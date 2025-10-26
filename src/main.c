/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 21:16:01 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/26 22:04:16 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Initialize arguments and core mutexes from CLI inputs.
 * @param a Global args to fill and own allocated forks/print mutex.
 * @param argc CLI count used to detect optional meals argument.
 * @param argv CLI vector to validate and parse.
 * @param i Loop index seed, typically 0.
 * @return 1 on success; 0 after printing an error and cleaning partial state.
 */
static int	init_args(t_args *a, int argc, char **argv, int i)
{
	if (!is_str_valid_number(argc, argv))
		return (0);
	if (!check_overflow_and_save_args(a, argc, argv, 0))
		return (0);
	a->forks = malloc(sizeof(pthread_mutex_t) * a->philo_num);
	if (!a->forks)
		return (print_error("failed to allocate memory for forks"), 0);
	while (i < a->philo_num)
	{
		if (pthread_mutex_init(&a->forks[i++], NULL))
		{
			destroy_fork_mutexes(a, i - 1);
			free(a->forks);
			print_error("failed to initialize fork mutex");
			return (0);
		}
	}
	if (pthread_mutex_init(&a->print_mutex, NULL))
	{
		destroy_fork_mutexes(a, a->philo_num);
		free(a->forks);
		print_error("failed to initilaize print mutex");
		return (0);
	}
	return (1);
}

/**
 * @brief Allocate and initialize philosopher records and their meal mutexes.
 * @param ph Output pointer to allocated philosopher array.
 * @param args Global arguments for counts, forks, and timing.
 * @param i Loop index seed, typically 0.
 * @return 1 on success; 0 with cleanup on allocation/mutex failure.
 */
static int	init_philos(t_philo **ph, t_args *args, int i)
{
	*ph = (t_philo *)malloc(sizeof(t_philo) * args->philo_num);
	if (!*ph)
		return (cleanup_on_philo_failure(args), 0);
	while (i < args->philo_num)
	{
		(*ph)[i].id = i + 1;
		(*ph)[i].args = args;
		(*ph)[i].meals_eaten = 0;
		(*ph)[i].last_meal_time = get_current_time();
		if ((i + 1) % 2 == 0)
		{
			(*ph)[i].left_fork = &args->forks[(i + 1) % args ->philo_num];
			(*ph)[i].right_fork = &args->forks[i];
		}
		else
		{
			(*ph)[i].right_fork = &args->forks[(i + 1) % args->philo_num];
			(*ph)[i].left_fork = &args->forks[i];
		}
		if (pthread_mutex_init(&(*ph)[i].meal_mutex, NULL))
			return (cleanup_on_meal_failure(args, *ph, i), 0);
		i++;
	}
	return (1);
}

/**
 * @brief Start philosopher threads with special handling for the single case.
 * @param a Global arguments containing counts and start_time.
 * @param ph Philosopher array to start.
 * @param i Index used for creation loop, typically 0.
 * @return 1 on success; 0 with cleanup when thread creation fails.
 */
static int	start_philo_threads(t_args *a, t_philo *ph, int i)
{
	a->start_time = get_current_time();
	if (a->philo_num == 1)
	{
		if ((pthread_create(&ph[i].thread, NULL, handle_single_philo, &ph[i]))
			!= 0)
		{
			cleanup_on_thread_failure(a, ph, i);
			return (0);
		}
	}
	else
	{
		while (i < a->philo_num)
		{
			if ((pthread_create(&ph[i].thread, NULL, t_philo_routine, &ph[i]))
				!= 0)
			{
				cleanup_on_thread_failure(a, ph, i);
				return (0);
			}
			i++;
		}
	}
	return (1);
}

/**
 * @brief Supervisory loop that detects deaths and completion then sets flags.
 * @param ph Philosopher array to check under meal_mutex.
 * @param a Global arguments with thresholds and flags.
 */
static void	monitor_loop(t_philo *ph, t_args *a)
{
	int		i;
	long	last;

	while (1)
	{
		i = 0;
		while (i < a->philo_num)
		{
			pthread_mutex_lock(&ph[i].meal_mutex);
			last = ph[i].last_meal_time;
			pthread_mutex_unlock(&ph[i].meal_mutex);
			if (get_current_time() - last > a->time_to_die)
			{
				a->simulation_finished = 1;
				a->died_philo = ph[i].id;
				return ;
			}
			i++;
		}
		if (a->number_must_eat > 0 && finish_if_all_eaten(ph, a))
			return ;
		usleep(1000);
	}
}

/**
 * @brief Entry point: parse, init, launch, monitor, report death, and cleanup.
 * @param argc CLI argument count[Command Line Interface].
 * @param argv CLI arguments.
 * @return EXIT_SUCCESS on normal termination; EXIT_FAILURE on early error.
 */
int	main(int argc, char **argv)
{
	t_args	args;
	t_philo	*philos;

	if (argc != 5 && argc != 6)
		return (print_error("invalid argument number"), EXIT_FAILURE);
	memset(&args, 0, sizeof(t_args));
	if (!init_args(&args, argc, argv, 0))
		return (EXIT_FAILURE);
	if (!init_philos(&philos, &args, 0))
		return (EXIT_FAILURE);
	if (!start_philo_threads(&args, philos, 0))
		return (EXIT_FAILURE);
	monitor_loop(philos, &args);
	print_died_philo(&args);
	cleanup_resources(&args, philos);
	return (EXIT_SUCCESS);
}
