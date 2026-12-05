/* ************************************************************************** */
/*                                                                            */
/*                                                                          */
/*                                                    :+:      :+:    :+:   */
/*   main.c                                           +:+ +:+         +:+   */
/*   By: chrl-hunter <chrl.hunter73@gmail.com>         +#+  +:+       +#+   */
/*                                                     +#+  +:+       +#+   */
/*   Created: 2026/12/03 16:21:41 by chrl-hunter               #+#    #+#   */
/*   Updated: 2026/12/03 16:21:41 by chrl-hunter       ###   #########.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdio.h>

int	main(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("ft_printf: Hola %s, letra %c y 100%%\n", "42", 'A');
	expected = printf("printf:    Hola %s, letra %c y 100%%\n", "42", 'A');
	printf("Caracteres: ft_printf = %d, printf = %d\n", actual, expected);
	return (actual != expected);
}
