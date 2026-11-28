/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-hac <imel-hac@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 14:14:38 by imel-hac          #+#    #+#             */
/*   Updated: 2026/11/21 14:14:41 by imel-hac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int	ft_putchar(char c);
int	ft_putstr(char *str);
int	ft_puthex(unsigned long nb, char format);
int	ft_putnbr(int nb);
int	ft_putptr(void *p);
int	ft_printf(const char *format, ...);
int	ft_put_uns_nbr(unsigned int nb);
#endif
