/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 16:22:37 by mohchams          #+#    #+#             */
/*   Updated: 2025/01/08 13:03:04 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stddef.h>
# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include <stdint.h>
# include <limits.h>
# include <stdarg.h>

int		check_base(char *base);
int		ft_percent_printf(void);
size_t	ft_strlen(const char *s);
int		ft_putnbr_unsigned(unsigned long long n);
int		ft_putstr_printf(char *s);
int		ft_putchar_printf(char c);
int		ft_putnbr_printf(int n);
int		ft_putnbr_hexa_printf(unsigned long long nb, char *base );
int		convert_str(char c, va_list args);
int		ft_printf(const char *str, ...);
int		ft_putptr_printf(void *ptr);

#endif
