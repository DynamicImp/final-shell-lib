#ifndef MYSHELL_H
#define MYSHELL_H

#include <stddef.h>

void sh_greet(const char *name);
int  sh_add(int a, int b);
void sh_upper(char *s);
void sh_now(char *buf, size_t buflen);

int  sh_gcd(int a, int b);
long sh_fact(int n);
void sh_reverse(char *s);
int  sh_count_files(const char *path);
long sh_count_lines(const char *path);
int  sh_rand(int min, int max);
int  sh_readfile(const char *path);
int  sh_writefile(const char *path, const char *text, int append);

#endif
