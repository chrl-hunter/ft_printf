/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cperez-h@student.42barcelona.com           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 16:26:59 by cperez-h          #+#    #+#             */
/*   Updated: 2026/12/17 17:43:42 by cperez-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_putbase(uintptr_t number, unsigned int base, char format)
{
	char	*digits;
	int		len;
	int		count;

	digits = "0123456789abcdef";
	if (format == 'X')
		digits = "0123456789ABCDEF";
	len = 0;
	if (number >= base)
	{
		len = ft_putbase(number / base, base, format);
		if (len < 0)
			return (-1);
	}
	count = ft_putchar(digits[number % base]);
	if (count < 0)
		return (-1);
	return (len + count);
}

int	ft_putnbr(int nbr)
{
	unsigned int	number;
	int				len;
	int				count;

	len = 0;
	number = nbr;
	if (nbr < 0)
	{
		len = ft_putchar('-');
		if (len < 0)
			return (-1);
		number = 0U - number;
	}
	count = ft_putbase(number, 10, 'x');
	if (count < 0)
		return (-1);
	return (len + count);
}

int	ft_putptr(void *ptr)
{
	int	len;

	if (!ptr)
		return (ft_putstr("(nil)"));
	if (ft_putstr("0x") < 0)
		return (-1);
	len = ft_putbase((uintptr_t)ptr, 16, 'x');
	if (len < 0)
		return (-1);
	return (len + 2);
}
