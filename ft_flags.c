/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_flags_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cperez-h@student.42barcelona.com           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:50:21 by cperez-h          #+#    #+#             */
/*   Updated: 2026/12/14 17:50:22 by cperez-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int ft_isflag(int c)
{
    return (ft_istype(c) || ft_isdigit(c) || ft_isspec(c));
}

int ft_isspec(int c)
{
    if (c == '-' || c == '0' || c == '.' || c = '*'
        || c == '#' || c == ' ' || c == '+')
        return (1);
    return (0);
}

int ft_istype(int c)
{
    if (c == 'c' || c == 's' || c == 'd' || c == 'i' || c == 'u'
        || c == 'x' || c == 'X' || c == 'p' || c == '%')
        return (1);
    return (0);
}

int ft_isdigit(int c)
{
    if (c >= '0' && c <= '9')
        return (1);
    return (0);
}
