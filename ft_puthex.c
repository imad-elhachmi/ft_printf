/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-hac <imel-hac@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 14:16:59 by imel-hac          #+#    #+#             */
/*   Updated: 2026/11/21 14:17:04 by imel-hac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthex(unsigned long nb, char format)
{
	int		count;
	int		tmp;
	char	*base;

	count = 0;
	if (format == 'x')
		base = "0123456789abcdef";
	else
		base = "0123456789ABCDEF";
	if (nb >= 16)
	{
		tmp = ft_puthex(nb / 16, format);
		if (tmp == -1)
			return (-1);
		count += tmp;
	}
	tmp = ft_putchar(base[nb % 16]);
	if (tmp == -1)
		return (-1);
	return (count + tmp);
}
