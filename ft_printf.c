/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cperez-h@student.42barcelona.com           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 14:32:50 by cperez-h          #+#    #+#             */
/*   Updated: 2026/12/11 01:04:06 by cperez-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

void	ft_format()
{
	int	len;

	len = 0;
	if (format == 'c')
		len += ft_printchar(va_args(args, int), flags);
	else if (format == 's')
		len += ft_printstr(va_args(args, const char *), flags);
	else if	(format == 'p')
		len += ft_print_ptr((unsigned long int)va_args(args, void *), flags);
	else if (format == 'd' || format == 'i')
		len += ft_printnbr(va_args(args, int), flags);
	else if (format == 'x')
		len += ft_printhex(va_args(args, unsigned int), 0, flags);
	else if (format == 'X')
		len += ft_printhex(va_args(args, unsigned int), 1, flags);
	else if (format == 'u')
		len += ft_print_unsigned(va_args(args, unsigned int), flags);
	else if (format == '%')
		len += ft_printchar('%', flags);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		len;
	int		i;

	if (!format || *format == '\0')
	i = 0;
	va_start(args, format);
	if (format[i] == '%')


	va_end(args);
	return (len);
}
