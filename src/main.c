/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 21:16:01 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/23 22:49:49 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_args(t_args *a, int argc, char **argv, int i)
{
	if (!is_str_valid_number(argc, argv))
		return (0);
	if (!check_overflow_and_save_args(a, argc, argv, 0))
		return (0);
	a->forks = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t) * a->philo_num);
	if (!a->forks)
		return (print_error("failed to allocate memory for forks"), 0);
	while (i < a->philo_num)
	{
		if (pthread_mutex_init(&a->forks[i], NULL))
		{
			destroy_fork_mutexes(a, i);
			free(a->forks);
			return (print_error("failed to initialize fork mutex"), 0);
		}
		i++;
	}
	if (pthread_mutex_init(&a->print_mutex, NULL))
	{
		destroy_fork_mutexes(a, i);
		free(a->forks);
		return (print_error("failed to initilaize print mutex"), 0);
	}
	return (1);
}

static int	init_philos(t_philo **ph, t_args *a, int i)
{
	*ph = (t_philo *)malloc(sizeof(t_philo) * a->philo_num);
	if (!*ph)
		return (cleanup_on_philo_failure(a), 0);
	while (i < a->philo_num)
	{
		(*ph)[i].id = i + 1;
		(*ph)[i].args = a;
		(*ph)[i].meals_eaten = 0;
		(*ph)[i].last_meal_time = get_current_time();
		if ((i + 1) % 2 == 0)
		{
			(*ph)[i].left_fork = &a->forks[(i + 1) % a ->philo_num];
			(*ph)[i].right_fork = &a->forks[i];
		}
		else
		{
			(*ph)[i].right_fork = &a->forks[(i + 1) % a->philo_num];
			(*ph)[i].left_fork = &a->forks[i];
		}
		if (pthread_mutex_init(&(*ph)[i].meal_mutex, NULL))
			return (cleanup_on_meal_failure(a, *ph, i), 0);
		i++;
	}
	return (1);
}

static int	start_philo_threads(t_args *a, t_philo *ph, int i)
{
	a->start_time = get_current_time();
	if (a->philo_num == 1)
	{
		if (pthread_create(&ph[i].thread, NULL, handle_single_philo, &ph[i]) != 0)
			return (cleanup_on_thread_failure(a, ph, i), 0);
		return (1);
	}
	while (i < a->philo_num)
	{
		if (pthread_create(&ph[i].thread, NULL, t_philo_routine, &ph[i]) != 0)
			return (cleanup_on_thread_failure(a, ph, i), 0);
		i++;
	}
	return (1);
}

/* monitor */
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
	cleanup_resources(&args, philos);
	return (EXIT_SUCCESS);
}
