/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-hac <imel-hac@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 14:14:07 by imel-hac          #+#    #+#             */
/*   Updated: 2026/11/21 14:14:13 by imel-hac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_format(char c, va_list *arg)
{
	if (c == '%')
		return (ft_putchar(c));
	else if (c == 'c')
		return (ft_putchar(va_arg(*arg, int)));
	else if (c == 's')
		return (ft_putstr(va_arg(*arg, char *)));
	else if (c == 'p')
		return (ft_putptr(va_arg(*arg, void *)));
	else if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(*arg, int)));
	else if (c == 'u')
		return (ft_put_uns_nbr(va_arg(*arg, unsigned int)));
	else if (c == 'x' || c == 'X')
		return (ft_puthex(va_arg(*arg, unsigned int), c));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	int		i;
	int		count;
	va_list	arg;

	if (!format)
		return (-1);
	va_start(arg, format);
	count = 0;
	while (*format)
	{
		i = 0;
		if (*format == '%' && *(format + 1))
			i = ft_format(*(++format), &arg);
		else
			i = ft_putchar(*format);
		if (i == -1)
		{
			va_end(arg);
			return (-1);
		}
		count += i;
		format++;
	}
	va_end(arg);
	return (count);
}
