/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cperez-h@student.42barcelona.com           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:34:14 by cperez-h          #+#    #+#             */
/*   Updated: 2026/12/17 18:06:40 by cperez-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_parse(va_list args, char const format)
{
	if (format == 'c')
		return (ft_putchar(va_arg(args, int)));
	if (format == 's')
		return (ft_putstr(va_arg(args, char *)));
	if (format == 'p')
		return (ft_putptr(va_arg(args, unsigned long long)));
	if (format == 'd' || format == 'i')
		return (ft_putnbr(va_arg(args, int)));
	if (format == 'u')
		return (ft_putbase(va_arg(args, unsigned int), 10, 'x'));
	if (format == 'x' || format == 'X')
		return (ft_putbase(va_arg(args, unsigned int), 16, format));
	if (format == '%')
		return (ft_putchar('%'));
	return (-1);
}

int	ft_printf(char const *format, ...)
{
	va_list	args;
	int		len;
	int		count;

	if (!format)
		return (-1);
	va_start(args, format);
	len = 0;
	count = 0;
	while (*format)
	{
		if (*format == '%')
			count = ft_parse(args, *++format);
		else
			count = ft_putchar(*format);
		if (count < 0)
			break ;
		len += count;
		format++;
	}
	va_end(args);
	if (count < 0)
		return (-1);
	return (len);
}
