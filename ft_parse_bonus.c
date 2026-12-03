/* ************************************************************************** */
/*                                                                            */
/*                                                                          */
/*                                                    :+:      :+:    :+:   */
/*   ft_parse_bonus.c                                 +:+ +:+         +:+   */
/*   By: chrl-hunter <chrl.hunter73@gmail.com>         +#+  +:+       +#+   */
/*                                                     +#+  +:+       +#+   */
/*   Created: 2026/12/03 16:21:41 by chrl-hunter               #+#    #+#   */
/*   Updated: 2026/12/03 16:21:41 by chrl-hunter       ###   #########.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	read_flag(char flag)
{
	if (flag == '-')
		return (LEFT);
	if (flag == '0')
		return (ZERO);
	if (flag == '#')
		return (ALT);
	if (flag == ' ')
		return (SPACE);
	if (flag == '+')
		return (PLUS);
	return (0);
}

static int	read_number(const char **format)
{
	int	value;
	int	digit;

	value = 0;
	while (**format >= '0' && **format <= '9')
	{
		digit = **format - '0';
		if (value > (INT_MAX - digit) / 10)
			value = INT_MAX;
		else
			value = value * 10 + digit;
		(*format)++;
	}
	return (value);
}

static int	read_dimension(const char **format, va_list *args)
{
	if (**format == '*')
	{
		(*format)++;
		return (va_arg(*args, int));
	}
	return (read_number(format));
}

static int	read_width(const char **format, t_spec *spec, va_list *args)
{
	int	width;

	width = read_dimension(format, args);
	if (width >= 0)
		return (width);
	spec->flags |= LEFT;
	if (width == INT_MIN)
		return (INT_MAX);
	return (-width);
}

const char	*ft_parse(const char *format, t_spec *spec, va_list *args)
{
	int	flag;

	spec->flags = 0;
	flag = read_flag(*format);
	while (flag)
	{
		spec->flags |= flag;
		format++;
		flag = read_flag(*format);
	}
	spec->width = read_width(&format, spec, args);
	spec->precision = -1;
	if (*format == '.')
	{
		format++;
		spec->precision = read_dimension(&format, args);
	}
	spec->conversion = *format;
	if (*format)
		format++;
	return (format);
}
