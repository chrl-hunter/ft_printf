/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cperez-h@student.42barcelona.com           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:33:37 by cperez-h          #+#    #+#             */
/*   Updated: 2026/12/10 14:48:43 by cperez-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_printchar()
{
	write(1, &c, 1);

	return (1);
}

int	ft_printstr()
{
	int	i;

	i = 0;
	while (str[i])
		i =+ ft_printchar(str[i]);
	return (i);
}

int	ft_print_ptr()
{
	int i;


}
