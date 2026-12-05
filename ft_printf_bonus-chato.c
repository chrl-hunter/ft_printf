/* ************************************************************************** */
/*                                                                            */
/*                                                                          */
/*                                                    :+:      :+:    :+:   */
/*   ft_printf_bonus.c                                +:+ +:+         +:+   */
/*   By: chrl-hunter <chrl.hunter73@gmail.com>         +#+  +:+       +#+   */
/*                                                     +#+  +:+       +#+   */
/*   Created: 2026/12/03 16:21:41 by chrl-hunter               #+#    #+#   */
/*   Updated: 2026/12/03 16:21:41 by chrl-hunter       ###   #########.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static const char	*read_string(int *length, int limit, va_list *args)
{
	const char	*text;

	if (limit < 0)
		limit = INT_MAX;
	text = va_arg(*args, char *);
	if (!text && limit < 6)
		text = "";
	else if (!text)
		text = "(null)";
	*length = ft_textlen(text, limit);
	return (text);
}

static int	print_text(t_spec spec, va_list *args)
{
	t_field	field;
	char	character;

	spec.flags &= LEFT;
	field.prefix = "";
	field.zeros = 0;
	field.length = 1;
	if (spec.conversion == 'c')
	{
		character = (char)va_arg(*args, int);
		field.text = &character;
	}
	else
		field.text = read_string(&field.length, spec.precision, args);
	return (ft_field(field, &spec));
}

static int	print_conversion(t_spec spec, va_list *args)
{
	char	conversion;

	conversion = spec.conversion;
	if (conversion == '%')
		return (ft_emit("%", 1));
	if (conversion == 'c' || conversion == 's')
		return (print_text(spec, args));
	if (conversion == 'd' || conversion == 'i' || conversion == 'u'
		|| conversion == 'x' || conversion == 'X' || conversion == 'p')
		return (ft_number(&spec, args));
	return (-1);
}

static int	print_format(const char **format, va_list *args)
{
	t_spec	spec;

	if (**format == '%')
	{
		*format = ft_parse(*format + 1, &spec, args);
		return (print_conversion(spec, args));
	}
	return (ft_emit((*format)++, 1));
}

int	ft_printf(char const *format, ...)
{
	va_list	args;
	int		total;

	va_start(args, format);
	total = 0;
	while (*format)
	{
		if (ft_count(&total, print_format(&format, &args)) < 0)
		{
			total = -1;
			break ;
		}
	}
	va_end(args);
	return (total);
}
