/* ************************************************************************** */
/*                                                                            */
/*                                                                          */
/*                                                    :+:      :+:    :+:   */
/*   ft_field_bonus.c                                 +:+ +:+         +:+   */
/*   By: chrl-hunter <chrl.hunter73@gmail.com>         +#+  +:+       +#+   */
/*                                                     +#+  +:+       +#+   */
/*   Created: 2026/12/03 16:21:41 by chrl-hunter               #+#    #+#   */
/*   Updated: 2026/12/03 16:21:41 by chrl-hunter       ###   #########.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	print_padding(char character, int length)
{
	char	buffer[64];
	int		index;
	int		chunk;

	index = 0;
	while (index < (int) sizeof(buffer))
		buffer[index++] = character;
	while (length > 0)
	{
		chunk = sizeof(buffer);
		if (chunk > length)
			chunk = length;
		if (ft_emit(buffer, chunk) < 0)
			return (-1);
		length -= chunk;
	}
	return (0);
}

static int	print_prefix(const char *prefix, int flags, int padding)
{
	if (!(flags & (LEFT | ZERO)) && print_padding(' ', padding) < 0)
		return (-1);
	if (ft_emit(prefix, ft_textlen(prefix, 2)) < 0)
		return (-1);
	if (!(flags & LEFT) && (flags & ZERO)
		&& print_padding('0', padding) < 0)
		return (-1);
	return (0);
}

int	ft_field(t_field field, const t_spec *spec)
{
	int	prefix_length;
	int	size;
	int	padding;

	prefix_length = ft_textlen(field.prefix, 2);
	if (field.zeros > INT_MAX - prefix_length)
		return (-1);
	size = prefix_length + field.zeros;
	if (field.length > INT_MAX - size)
		return (-1);
	size += field.length;
	padding = 0;
	if (spec->width > size)
		padding = spec->width - size;
	if (print_prefix(field.prefix, spec->flags, padding) < 0)
		return (-1);
	if (print_padding('0', field.zeros) < 0
		|| ft_emit(field.text, field.length) < 0)
		return (-1);
	if ((spec->flags & LEFT) && print_padding(' ', padding) < 0)
		return (-1);
	return (size + padding);
}
