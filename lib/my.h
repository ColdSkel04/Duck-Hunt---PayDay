/*
** EPITECH PROJECT, 2025
** my.h
** File description:
** Include the functions of libmy.a.
*/

#include <sys/types.h>
#include <sys/stat.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <fcntl.h>
#include <math.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <locale.h>
#include <langinfo.h>
#include <stdint.h>
#include <stdbool.h>
#include "csfml.h"

#ifndef MI_H
    #define MI_H

int my_putchar(char c);
int my_putnbr(int nb);
int my_putunsnbr(unsigned int nb);
int my_putoct(int nb);
int my_revputoct(int nb);
int my_putstr(const char *str);
int my_putfloat(float nb);
int my_putprinted(int *arg, int count);
int my_putscien(double nb);
int my_puthexa(unsigned int nb);
int my_bigx(unsigned int nb);
int my_putfloat_hexaupper(double nb);
int my_putfloat_hexa(double nb);
int flage_zero(double nb);
int flage_print(double nb);
int flage_decimalprint(int fulldecimal);
int bige_decimalprint(int fulldecimal);
int bige_print(double nb);
int bige_zero(double nb);
int my_bige(double nb);
int flaga(double nb);
int flaga_print(double nb);
int flaga_loop(double nb);
int flaga_big(double nb);
int flaga_print_big(double nb);
int flaga_loop_big(double nb);
int w_di(va_list);
int w_u(va_list);
int w_c(va_list);
int w_s(va_list);
int w_o(va_list);
int w_x(va_list);
int w_x2(va_list);
int w_f(va_list);
int w_e(va_list);
int w_e2(va_list);
int w_a(va_list);
int w_a2(va_list);
int w_p(va_list);
int w_z(va_list);
int w_n(va_list list, int count);
int specifier(const char *format, int count, int i, va_list list);
int my_printf(const char *, ...);
int multi_strcmp2(char *string, char *next);
int multi_strcmp(char *string, ...);
int my_strcmp(char *s1, char *s2);
int my_strlen(char *string);
int my_conststrlen(const char *string);
char *merge_path(const char *str1, char *str2);
int str_to_int(char *str);
int setting_up(int len, char *pattern);
int my_filelen(const char *filename);

#endif
