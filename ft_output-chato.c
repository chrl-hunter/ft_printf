/* ************************************************************************** */
/*                                                                            */
/*                                                                          */
/*   ft_output-chato.c                                  :+:      :+:    :+:   */
/*   ft_output.c                                      +:+ +:+         +:+   */
/*   By: chrl-hunter <chrl.hunter73@gmail.com>         +#+  +:+       +#+   */
/*                                                     +#+  +:+       +#+   */
/*   Created: 2026/12/03 16:21:41 by chrl-hunter               #+#    #+#   */
/*   Updated: 2026/12/03 16:21:41 by chrl-hunter       ###   #########.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_emit(const char *text, int length)
{
	int		offset;
	ssize_t	written;

	offset = 0;
	while (offset < length)
	{
		written = write(1, text + offset, length - offset);
		if (written <= 0)
			return (-1);
		offset += written;
	}
	return (length);
}

int	ft_textlen(const char *text, int limit)
{
	int	length;

	length = 0;
	while (length < limit && text[length])
		length++;
	return (length);
}

char	*ft_digits(char *end, uintptr_t number, unsigned int base, char upper)
{
	const char	*alphabet;

	alphabet = "0123456789abcdef";
	if (upper == 'X')
		alphabet = "0123456789ABCDEF";
	*--end = alphabet[number % base];
	number /= base;
	while (number)
	{
		*--end = alphabet[number % base];
		number /= base;
	}
	return (end);
}

int	ft_count(int *total, int written)
{
	if (written < 0 || written > INT_MAX - *total)
		return (-1);
	*total += written;
	return (0);
}
