/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   atol.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smolines <smolines@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 15:01:53 by smolines          #+#    #+#             */
/*   Updated: 2024/11/21 17:45:33 by smolines         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_is_space(char str)
{
	if ((str > 8 && str < 14) || (str == 32))
		return (1);
	else
		return (0);
}

static int	verifsigne(long long int result)
{
	if ((result < -2147483648) || (result > 2147483647))
		return (-1);
	if (result <= 0)
		return (-1);
	return ((int)result);
}

int	ft_atol(char *nptr)
{
	long long int	i;
	long long int	signe;
	long long int	nombre;

	nombre = 0;
	signe = 1;
	i = 0;
	while (ft_is_space(nptr[i]) == 1)
		i++;
	if (nptr[i] == '+')
		i++;
	else if (nptr[i] == '-')
	{
		signe = -signe;
		i++;
	}
	while ((nptr[i] > 47) && (nptr[i] < 58))
	{
		nombre = 10 * nombre + nptr[i] - 48;
		i++;
	}
	if (verifsigne (signe * nombre) == -1)
		return (-1);
	return ((int)signe * nombre);
}
