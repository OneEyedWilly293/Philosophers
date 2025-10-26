/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 19:59:52 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/26 21:58:16 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Get the current monotonic-like time in milliseconds for logs and
 *		timing.
 * @return Milliseconds since epoch truncated to ms using gettimeofday.
 */
long	get_current_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000);
}

/**
 * @brief Convert a numeric C-string to long with optional sign and range
 * 		checks.
 * @param str Input string, may start with spaces and a leading '+' or '-'.
 * @return Parsed value on success; 0 if overflow/underflow or invalid pattern
 * 		is detected.
 */
long	ft_atoi(const char *str)
{
	int		sign;
	long	num;

	sign = 1;
	num = 0;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		num = num * 10 + (*str - '0');
		if (sign == 1 && num > INT_MAX)
			return (0);
		else if (sign == -1 && (-1 * num) < INT_MIN)
			return (0);
		str++;
	}
	return (num * sign);
}

/**
 * @brief Validate that all CLI arguments are canonical non-empty unsigned
 * 		integers.
 * @param argc Argument count from main.
 * @param argv Argument vector from main.
 * @return 1 if every argument matches [+],[0-9]+ and is non-empty; otherwise 0
 * 		 with error printed.
 */
int	is_str_valid_number(int argc, char **argv)
{
	int	i;
	int	j;

	i = 1;
	while (i < argc)
	{
		j = 0;
		if (argv[i][j] == '\0')
			return (print_error("invalid argument"), 0);
		if (argv[i][j] == '+')
			j++;
		if (argv[i][j] == '\0')
			return (print_error("invalid argument"), 0);
		while (argv[i][j])
		{
			if (argv[i][j] < '0' || argv[i][j] > '9')
				return (print_error("invalid argument"), 0);
			j++;
		}
		i++;
	}
	return (1);
}

/**
 * @brief Parse and store simulation arguments while enforcing INT bounds.
 * @param a Output structure to receive parsed values.
 * @param argc Argument count to detect optional meals parameter.
 * @param argv Argument vector strings to parse.
 * @param t Scratch accumulator used for parsing; ignored on call.
 * @return 1 on success; 0 on invalid ranges or allocation failures with error
 * 		 printed.
 */
int	check_overflow_and_save_args(t_args *a, int argc, char **argv, long t)
{
	t = ft_atoi(argv[1]);
	if (t <= 0 || t > INT_MAX)
		return (print_error("invalid number_of_philos"), 0);
	a->philo_num = (int)t;
	t = ft_atoi(argv[2]);
	if (t <= 0 || t > INT_MAX)
		return (print_error("invalid time_to_die"), 0);
	a->time_to_die = (int)t;
	t = ft_atoi(argv[3]);
	if (t <= 0 || t > INT_MAX)
		return (print_error("invalid time_to_eat"), 0);
	a->time_to_eat = (int)t;
	t = ft_atoi(argv[4]);
	if (t <= 0 || t > INT_MAX)
		return (print_error("invalid time_to_sleep"), 0);
	a->time_to_sleep = (int)t;
	a->number_must_eat = -1;
	if (argc == 6)
	{
		t = ft_atoi(argv[5]);
		if (t <= 0 || t > INT_MAX)
			return (print_error("invalid number_must_eat"), 0);
		a->number_must_eat = (int)t;
	}
	return (1);
}
