/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cperez-h@student.42barcelona.com           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 14:32:50 by cperez-h          #+#    #+#             */
/*   Updated: 2026/12/13 22:42:58 by cperez-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"
#include <__stdarg_va_list.h>

int	ft_print_arg(char format, va_list args, t_flags flags)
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

int ft_parse_flags(const char *str, int i, va_list args, t_flags *flags)
{
    while (str[i] && ft_isflag(str[i]))
    {
        if (str[i] == '-')
            *flags = ft_flag_left(*flags);
        if (str[i] == '#')
            flags->hash = 1;
        if (str[i] == ' ')
            flags->space = 1;
        if (str[i] == '+')
            flags->plus = 1;
        if (str[i] == '0' && flags->left == 0 && flags->width == 0)
            flags->zero = 1;
        if (str[i] == '.')
            i = ft_flag_precision(*str, pos, *args, *flags)
    }
}

int ft_parse(const char *str, va_list args)
{
	int		i;
	int		x;
	int		count;
	t_flags	flags;

	i = 0;
	count = 0;
	while (str[i])
	{
		flags = ft_flags_init();
		if (str[i] == '%' && str[i + 1] != '\0')
		{
			x = ft_parse_flags(str, i, args, &flags);
			if (flags.spec > 0)
				i = x;
			if (str[i] != '\0' && flags.spec )
				count += ft_print_arg(str[i], args, flags);
			else if (str[i] != '\0')
				count += ft_print_c(str[i]);
		}
		else
			count += ft_print_c(str[i]);
	}
	i++:
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		len;

	if (!format || *format == '\0')
	    return (0);
	len = 0;
	va_start(args, format);
	len = ft_parse(format, args);
	va_end(args);
	free(args);
	return (len);
}
