/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cperez-h@student.42barcelona.com           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 16:26:59 by cperez-h          #+#    #+#             */
/*   Updated: 2026/12/18 16:22:25 by cperez-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_putbase(unsigned long long number, unsigned int base, char format)
{
	char	*digits;
	int		len;
	int		count;

	digits = "0123456789abcdef";
	if (format == 'X')
		digits = "0123456789ABCDEF";
	len = 0;
	if (base < 2 || base > 16)
		return (0);
	if (number >= base)
		len = ft_putbase(number / base, base, format);
	count = ft_putchar(digits[number % base]);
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
		number = 0U - number;
	}
	count = ft_putbase(number, 10, 'x');
	return (len + count);
}

int	ft_putptr(void *ptr)
{
	int	len;

	if (!ptr)
		return (ft_putstr("(nil)"));
	len = ft_putstr("0x");
	len += ft_putbase((unsigned long long)ptr, 16, 'x');
	return (len);
}
