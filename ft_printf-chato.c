/* ************************************************************************** */
/*                                                                            */
/*                                                                          */
/*                                                    :+:      :+:    :+:   */
/*   ft_printf.c                                      +:+ +:+         +:+   */
/*   By: chrl-hunter <chrl.hunter73@gmail.com>         +#+  +:+       +#+   */
/*                                                     +#+  +:+       +#+   */
/*   Created: 2026/12/03 16:21:41 by chrl-hunter               #+#    #+#   */
/*   Updated: 2026/12/03 16:21:41 by chrl-hunter       ###   #########.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print_number(uintptr_t number, char conversion, int negative)
{
	char	buffer[sizeof(uintptr_t) * CHAR_BIT + 2];
	char	*end;
	char	*start;

	end = buffer + sizeof(buffer);
	if (conversion == 'x' || conversion == 'X' || conversion == 'p')
		start = ft_digits(end, number, 16, conversion);
	else
		start = ft_digits(end, number, 10, conversion);
	if (conversion == 'p')
	{
		*--start = 'x';
		*--start = '0';
	}
	else if (negative)
		*--start = '-';
	return (ft_emit(start, end - start));
}

static int	print_numeric(char conversion, va_list *args)
{
	int			value;
	uintptr_t	number;

	if (conversion == 'd' || conversion == 'i')
	{
		value = va_arg(*args, int);
		number = (unsigned int)value;
		if (value < 0)
			number = 0u - (unsigned int)value;
		return (print_number(number, conversion, value < 0));
	}
	if (conversion == 'p')
	{
		number = (uintptr_t)va_arg(*args, void *);
		if (number == 0)
			return (ft_emit("(nil)", 5));
		return (print_number(number, conversion, 0));
	}
	if (conversion == 'u' || conversion == 'x' || conversion == 'X')
		return (print_number(va_arg(*args, unsigned int), conversion, 0));
	return (-1);
}

static int	print_conversion(char conversion, va_list *args)
{
	char		character;
	const char	*text;

	if (conversion == 'c')
	{
		character = (char)va_arg(*args, int);
		return (ft_emit(&character, 1));
	}
	if (conversion == 's')
	{
		text = va_arg(*args, char *);
		if (!text)
			text = "(null)";
		return (ft_emit(text, ft_textlen(text, INT_MAX)));
	}
	if (conversion == '%')
		return (ft_emit("%", 1));
	return (print_numeric(conversion, args));
}

int	ft_printf(char const *format, ...)
{
	va_list	args;
	int		total;
	int		written;

	va_start(args, format);
	total = 0;
	while (*format)
	{
		if (*format == '%')
			written = print_conversion(*++format, &args);
		else
			written = ft_emit(format, 1);
		if (ft_count(&total, written) < 0)
		{
			total = -1;
			break ;
		}
		format++;
	}
	va_end(args);
	return (total);
}
