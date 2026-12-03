NAME = libftprintf.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
AR = ar
ARFLAGS = rcs

COMMON = ft_output.o
MANDATORY = ft_printf.o $(COMMON)
BONUS = ft_printf_bonus.o ft_parse_bonus.o ft_field_bonus.o \
	ft_number_bonus.o $(COMMON)
MODE = mandatory
OBJECTS = $(MANDATORY)

ifeq ($(MODE),bonus)
OBJECTS = $(BONUS)
endif

all: $(NAME)

$(NAME): $(OBJECTS) .build-$(MODE)
	rm -f $@
	$(AR) $(ARFLAGS) $@ $(OBJECTS)

.build-$(MODE):
	rm -f .build-mandatory .build-bonus
	touch $@

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

$(filter %_bonus.o,$(BONUS)): ft_printf_bonus.h

bonus:
	$(MAKE) MODE=bonus $(NAME)

clean:
	rm -f $(MANDATORY) $(BONUS) .build-mandatory .build-bonus

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all bonus clean fclean re
