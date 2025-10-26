/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_state.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 19:14:26 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/26 22:09:21 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Print a single-line error message.
 * @param msg Null-terminated message to print.
 */
void	print_error(const char *msg)
{
	printf("%s\n", msg);
}

/**
 * @brief Small, allocation-free integer-to-string helper for logs.
 * @param n Non-negative integer to format.
 * @param buf Destination buffer large enough for up to 32-bit int.
 * @return Number of characters written to buf.
 */
static int	ft_itoa(int n, char *buf)
{
	int		len;
	char	tmp[12];
	int		i;

	len = 0;
	if (n == 0)
	{
		buf[0] = '0';
		return (1);
	}
	while (n > 0)
	{
		tmp[len++] = '0' + (n % 10);
		n /= 10;
	}
	i = 0;
	while (i < len)
	{
		buf[i] = tmp[len - i - 1];
		i++;
	}
	return (len);
}

/**
 * @brief Print the final death line once the monitor detects a death.
 * @param args Global arguments containing time base and died_philo ID.
 */
void	print_died_philo(t_args *args)
{
	long	ts_ms;

	usleep(1000);
	ts_ms = get_current_time() - args->start_time;
	if (!args->all_eaten)
		printf("%ld %d %s\n", ts_ms, args->died_philo, "died");
}

/**
 * @brief Print a timestamped state line in a single write under a print mutex.
 * @param philo Philosopher whose state is printed.
 * @param state Constant string like \"is eating\" or \"has taken a fork\".
 * @note Skips printing after simulation_finished to avoid noisy tails.
 */
void	print_state(t_philo *philo, const char *state)
{
	char	buffer[64];
	int		pos;
	int		len;
	int		ts;

	pos = 0;
	if (!philo->args->simulation_finished)
	{
		pthread_mutex_lock(&philo->args->print_mutex);
		ts = get_current_time() - philo->args->start_time;
		pos += ft_itoa(ts, buffer + pos);
		buffer[pos++] = ' ';
		pos += ft_itoa(philo->id, buffer + pos);
		buffer[pos++] = ' ';
		len = 0;
		while (state[len])
			buffer[pos++] = state[len++];
		buffer[pos++] = '\n';
		write (STDOUT_FILENO, buffer, pos);
		pthread_mutex_unlock(&philo->args->print_mutex);
	}
}
