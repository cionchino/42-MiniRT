/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mathlib.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daromoli <daromoli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 19:46:04 by daromoli          #+#    #+#             */
/*   Updated: 2025/06/30 16:25:08 by daromoli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MATHLIB_H
# define MATHLIB_H

//	Libft headers
# include "../Libft/original_libft.h"
# include "../Personal-Libft/personal_libft.h"

//	System math library
# include <math.h>

//	Integers limits
# include <limits.h>

//	Define Pi
# ifndef M_PI
#  define M_PI 3.14159265358979323846
# endif

//	Structure of a complex number
typedef struct s_complex
{
	double_t	real;
	double_t	imag;
}				t_complex;

//	Functions in file complex_operations1.c
t_complex	ft_c_init(double_t real, double_t imag);
t_complex	ft_c_conj(t_complex z);
double_t	ft_c_module2(t_complex z);
double_t	ft_c_module(t_complex z);
double_t	ft_c_argument(t_complex z);

//	Functions in file complex_operations2.c
t_complex	ft_c_sum(t_complex z1, t_complex z2);
t_complex	ft_c_difference(t_complex z1, t_complex z2);
t_complex	ft_c_multiplication(t_complex z1, t_complex z2);
t_complex	ft_c_reciprocal(t_complex z);
t_complex	ft_c_division(t_complex z1, t_complex z2);

//	Function in file complex_operations3.c
t_complex	ft_c_pow(t_complex z, int exp);

typedef struct s_scale
{
	double_t	min;
	double_t	max;
}				t_scale;

//	Other functions in their respective files
double_t	ft_scale(double_t num, t_scale old, t_scale new);

typedef struct s_vector
{
	double_t	x;
	double_t	y;
	double_t	z;
}				t_vector;

#endif