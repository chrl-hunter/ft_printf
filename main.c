#include <stdarg.h>
#include <stdio.h>
#include <limits.h>
#include "ft_printf.h"

int	main(void)
{
	int	standard;
	int	custom;
	int	value;

	setvbuf(stdout, NULL, _IONBF, 0);
	value = 42;
	printf("--- Characters, strings and percent ---\n");
	standard = printf("printf:    [%c] [%s] [%%]\n", 'A', "Hello");
	custom = ft_printf("ft_printf: [%c] [%s] [%%]\n", 'A', "Hello");
	printf("Return values: printf=%d, ft_printf=%d\n\n", standard, custom);
	printf("--- Signed integers ---\n");
	standard = printf("printf:    [%d] [%i] [%d] [%d]\n",
			0, -42, INT_MIN, INT_MAX);
	custom = ft_printf("ft_printf: [%d] [%i] [%d] [%d]\n",
			0, -42, INT_MIN, INT_MAX);
	printf("Return values: printf=%d, ft_printf=%d\n\n", standard, custom);
	printf("--- Unsigned integers and hexadecimal ---\n");
	standard = printf("printf:    [%u] [%u] [%x] [%X]\n",
			0U, UINT_MAX, 255U, 255U);
	custom = ft_printf("ft_printf: [%u] [%u] [%x] [%X]\n",
			0U, UINT_MAX, 255U, 255U);
	printf("Return values: printf=%d, ft_printf=%d\n\n", standard, custom);
	printf("--- Pointer ---\n");
	standard = printf("printf:    [%p]\n", (void *)&value);
	custom = ft_printf("ft_printf: [%p]\n", (void *)&value);
	printf("Return values: printf=%d, ft_printf=%d\n", standard, custom);
	return (0);
}
