/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cperez-h@student.42barcelona.com           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 17:28:32 by cperez-h          #+#    #+#             */
/*   Updated: 2026/12/17 18:07:34 by cperez-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdarg.h>

int	ft_parse(va_list args, char const format);
int	ft_printf(char const *format, ...);

int	ft_putchar(int c);
int	ft_putstr(char *str);

int	ft_putnbr(int nbr);
int	ft_putbase(unsigned long long number,
		unsigned int base, char format);
int	ft_putptr(void *ptr);

#endif
