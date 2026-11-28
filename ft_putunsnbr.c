/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putunsnbr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-hac <imel-hac@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 14:19:24 by imel-hac          #+#    #+#             */
/*   Updated: 2026/11/21 14:19:26 by imel-hac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_put_uns_nbr(unsigned int nb)
{
	int	count;
	int	tmp;

	count = 0;
	if (nb > 9)
	{
		tmp = ft_put_uns_nbr(nb / 10);
		if (tmp == -1)
			return (-1);
		count += tmp;
	}
	tmp = ft_putchar((nb % 10) + 48);
	if (tmp == -1)
		return (-1);
	return (count + tmp);
}
