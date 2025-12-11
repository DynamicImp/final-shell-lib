#include <stdio.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include "myshell.h"

void sh_greet(const char *name) {
    if (!name || !*name) name = "friend";
    printf("Hello, %s!\n", name);
}

int sh_add(int a, int b) {
    return a + b;
}

void sh_upper(char *s) {
    if (!s) return;
    for (; *s; ++s) *s = (char)toupper((unsigned char)*s);
}

void sh_now(char *buf, size_t buflen) {
    if (!buf || buflen == 0) return;
    time_t t = time(NULL);
    struct tm tmv;
    localtime_r(&t, &tmv);
    strftime(buf, buflen, "%Y-%m-%d %H:%M:%S", &tmv);
}

int sh_gcd(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

long sh_fact(int n) {
    if (n < 0) return -1;
    if (n > 12) return -1;
    long f = 1;
    for (int i = 2; i <= n; ++i) f *= i;
    return f;
}

void sh_reverse(char *s) {
    if (!s) return;
    size_t len = strlen(s);
    for (size_t i = 0; i < len / 2; ++i) {
        char tmp = s[i];
        s[i] = s[len - 1 - i];
        s[len - 1 - i] = tmp;
    }
}

int sh_count_files(const char *path) {
    if (!path) return -1;
    DIR *d = opendir(path);
    if (!d) return -1;
    int count = 0;
    for (;;) {
        struct dirent *e = readdir(d);
        if (!e) break;
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
        count++;
    }
    closedir(d);
    return count;
}

long sh_count_lines(const char *path) {
    if (!path) return -1;
    FILE *f = fopen(path, "r");
    if (!f) return -1;
    long lines = 0;
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') lines++;
    }
    fclose(f);
    return lines;
}

int sh_rand(int min, int max) {
    if (max < min) return 0;
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned)time(NULL));
        seeded = 1;
    }
    if (min == max) return min;
    long range = (long)max - (long)min + 1;
    return (int)(min + (rand() % range));
}

int sh_readfile(const char *path) {
    if (!path) return -1;
    FILE *f = fopen(path, "r");
    if (!f) return -1;
    char buf[1024];
    while (fgets(buf, sizeof(buf), f)) fputs(buf, stdout);
    fclose(f);
    return 0;
}

int sh_writefile(const char *path, const char *text, int append) {
    if (!path || !text) return -1;
    FILE *f = fopen(path, append ? "a" : "w");
    if (!f) return -1;
    fputs(text, f);
    fputc('\n', f);
    fclose(f);
    return 0;
}
