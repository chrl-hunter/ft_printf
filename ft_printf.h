/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cperez-h@student.42barcelona.com           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 14:50:01 by cperez-h          #+#    #+#             */
/*   Updated: 2026/12/04 15:29:58 by cperez-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINFT_H
# define FT_PRINTF_H

#include <type_traits>
# include <unistd.h>
# include <stdarg.h>

typedef struct s_flags
{
    int spec;
    int width;
    int left;
    int zero;
    int star;
    int precision;
    int hash;
    int space;
    int plus;
}   t_flags;

// ft_printf.c
int ft_print_arg(char type, va_list args, t_flags flags);
int ft_parse_flags(const char *str, int i, va_list args, t_flags *flags);
int ft_parse(const char *str, va_list args);
int ft_printf(const char *format, ...);

// ft_flags.c
int ft_isflag(int c);
int ft_isspec(int c);
int ft_istype(int c);
int ft_isdigit(int c);

//ft_printf_utils.c

#endif
