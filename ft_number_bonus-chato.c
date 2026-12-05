/* ************************************************************************** */
/*                                                                            */
/*                                                                          */
/*                                                    :+:      :+:    :+:   */
/*   ft_number_bonus.c                                +:+ +:+         +:+   */
/*   By: chrl-hunter <chrl.hunter73@gmail.com>         +#+  +:+       +#+   */
/*                                                     +#+  +:+       +#+   */
/*   Created: 2026/12/03 16:21:41 by chrl-hunter               #+#    #+#   */
/*   Updated: 2026/12/03 16:21:41 by chrl-hunter       ###   #########.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static uintptr_t	read_value(char conversion, va_list *args, int *negative)
{
	int	value;

	*negative = 0;
	if (conversion == 'p')
		return ((uintptr_t)va_arg(*args, void *));
	if (conversion == 'd' || conversion == 'i')
	{
		value = va_arg(*args, int);
		if (value < 0)
		{
			*negative = 1;
			return (0u - (unsigned int)value);
		}
		return ((unsigned int)value);
	}
	return (va_arg(*args, unsigned int));
}

static const char	*number_prefix(t_spec spec, uintptr_t value, int negative)
{
	if (spec.conversion == 'p')
		return ("0x");
	if ((spec.flags & ALT) && value && spec.conversion == 'x')
		return ("0x");
	if ((spec.flags & ALT) && value && spec.conversion == 'X')
		return ("0X");
	if (spec.conversion == 'd' || spec.conversion == 'i')
	{
		if (negative)
			return ("-");
		if (spec.flags & PLUS)
			return ("+");
		if (spec.flags & SPACE)
			return (" ");
	}
	return ("");
}

static t_field	number_field(t_spec spec, uintptr_t value, int sign, char *end)
{
	t_field	field;
	int		base;

	base = 10;
	if (spec.conversion == 'p' || spec.conversion == 'x'
		|| spec.conversion == 'X')
		base = 16;
	field.prefix = number_prefix(spec, value, sign);
	field.text = ft_digits(end, value, base, spec.conversion);
	field.length = end - field.text;
	if (!value && spec.precision == 0)
		field.length = 0;
	field.zeros = 0;
	if (spec.precision > field.length)
		field.zeros = spec.precision - field.length;
	return (field);
}

int	ft_number(const t_spec *spec, va_list *args)
{
	char		buffer[sizeof(uintptr_t) * CHAR_BIT];
	t_field		field;
	t_spec		style;
	uintptr_t	value;
	int			negative;

	style = *spec;
	value = read_value(style.conversion, args, &negative);
	field = number_field(style, value, negative, buffer + sizeof(buffer));
	if (style.precision >= 0)
		style.flags &= ~ZERO;
	if (style.conversion == 'p' && !value)
	{
		style.flags &= ~ZERO;
		field.prefix = "";
		field.text = "(nil)";
		field.length = 5;
		field.zeros = 0;
	}
	return (ft_field(field, &style));
}
