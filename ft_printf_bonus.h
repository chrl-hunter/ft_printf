/* ************************************************************************** */
/*                                                                            */
/*                                                                          */
/*                                                    :+:      :+:    :+:   */
/*   ft_printf_bonus.h                                +:+ +:+         +:+   */
/*   By: chrl-hunter <chrl.hunter73@gmail.com>         +#+  +:+       +#+   */
/*                                                     +#+  +:+       +#+   */
/*   Created: 2026/12/03 16:21:41 by chrl-hunter               #+#    #+#   */
/*   Updated: 2026/12/03 16:21:41 by chrl-hunter       ###   #########.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include "ft_printf.h"

# define LEFT 1
# define ZERO 2
# define ALT 4
# define SPACE 8
# define PLUS 16

typedef struct s_spec
{
	int		flags;
	int		width;
	int		precision;
	char	conversion;
}	t_spec;

typedef struct s_field
{
	const char	*prefix;
	const char	*text;
	int			length;
	int			zeros;
}	t_field;

const char	*ft_parse(const char *format, t_spec *spec, va_list *args);
int			ft_field(t_field field, const t_spec *spec);
int			ft_number(const t_spec *spec, va_list *args);

#endif
