/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 18:25:30 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/26 19:25:05 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdlib.h>	/* malloc, free */
# include <stdio.h>		/* printf */
# include <unistd.h>	/* usleep, write */
# include <string.h>	/* memset */
# include <limits.h>	/* INT_MAX */
# include <sys/time.h>	/* gettimeofday */
# include <pthread.h>	/* phread_* APIs */
# include <stdatomic.h>	/* atomic_int */

/* Shared configuration and simulation state */
typedef struct s_args
{
	int				philo_num;
	long			start_time;
	long			time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				number_must_eat;
	int				died_philo;
	int				all_eaten;
	atomic_int		simulation_finished;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
}	t_args;

/* Per-philosopher runtime data */
typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_args			*args;
	pthread_mutex_t	meal_mutex;
}	t_philo;

/* main.c */
int		check_overflow_and_save_args(t_args *args, int argc, char **argv,
			long t);
int		is_str_valid_number(int argc, char **argv);

/* utils.c */
long	get_current_time(void);
long	ft_atoi(const char *str);

/* print_state.c */
void	print_error(const char *msg);
void	print_state(t_philo *philo, const char *state);
void	print_died_philo(t_args *args);

/* philo_routine utils.c */
void	sleep_until(t_args *args, long target_time_ms);
void	take_forks(t_philo *philo);
void	eat(t_philo *philo);
void	put_forks(t_philo *philo);
void	sleep_philo(t_philo *philo);

/* philo_routine.c */
void	*t_philo_routine(void *ptr);

/* monitor_philo.c */
int		finish_if_all_eaten(t_philo *philos, t_args *args);
void	*handle_single_philo(void *ptr);

/* manage_resources.c */
void	destroy_fork_mutexes(t_args *args, int fork_count);
void	cleanup_on_philo_failure(t_args *args);
void	cleanup_on_meal_failure(t_args *args, t_philo *philos, int meal_count);
void	cleanup_on_thread_failure(t_args *args, t_philo *philos,
			int thread_count);
void	cleanup_resources(t_args *args, t_philo *philos);

#endif
