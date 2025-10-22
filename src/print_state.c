/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_state.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 19:14:26 by jgueon            #+#    #+#             */
/*   Updated: 2025/10/22 22:11:51 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_error(const char *msg)
{
	printf("%s\n", msg);
}

/* Small, allocation-free integer to string helper for logs [return]. */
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

void	print_died_philo(t_args *args)
{
	long	timestamp;

	usleep(1000);
	if (args->all_eaten)
		return ;
	pthread_mutex_lock(&args->print_mutex);
	timestamp = get_current_time() - args->start_time;
	printf("%ld %d %s\n", timestamp, args->died_philo, "died");
	pthread_mutex_unlock(&args->print_mutex);
}

void	print_state(t_philo *philo, const char *state)
{
	char	buffer[64];
	int		pos;
	int		len;
	int		ts;

	if (philo->args->simulation_finished)
		return ;
	pthread_mutex_lock(&philo->args->print_mutex);
	if (philo->args->simulation_finished)
	{
		pthread_mutex_unlock(&philo->args->print_mutex);
		return ;
	}
	pos = 0;
	ts = (int)(get_current_time() - philo->args->start_time);
	pos += ft_itoa(ts, buffer + pos);
	buffer[pos++] = ' ';
	pos += ft_itoa(philo->id, buffer + pos);
	buffer[pos++] = ' ';
	len = 0;
	while (state[len])
	{
		buffer[pos++] = state[len];
		len++;
	}
	buffer[pos++] = '\n';
	write(STDOUT_FILENO, buffer, pos);;
	pthread_mutex_unlock(&philo->args->print_mutex);
}
