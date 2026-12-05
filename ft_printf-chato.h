/* ************************************************************************** */
/*                                                                            */
/*                                                                          */
/*   ft_printf-chato.h                                  :+:      :+:    :+:   */
/*   ft_printf.h                                      +:+ +:+         +:+   */
/*   By: chrl-hunter <chrl.hunter73@gmail.com>         +#+  +:+       +#+   */
/*                                                     +#+  +:+       +#+   */
/*   Created: 2026/12/03 16:21:41 by chrl-hunter               #+#    #+#   */
/*   Updated: 2026/12/03 16:21:41 by chrl-hunter       ###   #########.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <limits.h>
# include <stdarg.h>
# include <stdint.h>
# include <unistd.h>

int		ft_printf(char const *format, ...);
int		ft_emit(const char *text, int length);
int		ft_textlen(const char *text, int limit);
char	*ft_digits(char *end, uintptr_t number, unsigned int base, char upper);
int		ft_count(int *total, int written);

#endif
