#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#include "myshell.h"

#define MAXLINE 2048
#define MAXARGS 128

static int parse(char *line, char *argv[], int maxargs) {
    int n = 0;
    char *tok = strtok(line, " \t\r\n");
    while (tok && n < maxargs - 1) {
        argv[n++] = tok;
        tok = strtok(NULL, " \t\r\n");
    }
    argv[n] = NULL;
    return n;
}

static void join_args(char *dst, size_t cap, char *argv[], int start) {
    dst[0] = '\0';
    for (int i = start; argv[i]; i++) {
        if (i > start) strncat(dst, " ", cap - strlen(dst) - 1);
        strncat(dst, argv[i], cap - strlen(dst) - 1);
    }
}

static void print_help(void) {
    puts("Built-ins:");
    puts("  help                  Show this help");
    puts("  exit                  Exit the shell");
    puts("  greet [name]          Greet a user");
    puts("  add A B               Add two integers");
    puts("  upper TEXT            Uppercase text");
    puts("  now                   Print current time");
    puts("  gcd A B               Greatest common divisor");
    puts("  fact N                Factorial (0..12)");
    puts("  reverse TEXT          Reverse the text");
    puts("  countfiles PATH       Count entries in a directory");
    puts("  countlines FILE       Count lines in a file");
    puts("  rand MIN MAX          Random integer in range");
    puts("  read FILE             Print file contents");
    puts("  write FILE TEXT       Overwrite file with text");
    puts("  append FILE TEXT      Append text to file");
    puts("External commands run via fork/exec, for example ls or mkdir.");
}

int main(void) {
    char line[MAXLINE];

    for (;;) {
        printf("> ");
        fflush(stdout);
        if (!fgets(line, sizeof(line), stdin)) break;

        char *argv[MAXARGS];
        int argc = parse(line, argv, MAXARGS);
        if (argc == 0) continue;

        if (strcmp(argv[0], "exit") == 0) {
            break;
        } else if (strcmp(argv[0], "help") == 0) {
            print_help();
        } else if (strcmp(argv[0], "greet") == 0) {
            const char *name = (argc > 1 ? argv[1] : NULL);
            sh_greet(name);
        } else if (strcmp(argv[0], "add") == 0) {
            if (argc < 3) puts("usage: add A B");
            else printf("%d\n", sh_add(atoi(argv[1]), atoi(argv[2])));
        } else if (strcmp(argv[0], "upper") == 0) {
            if (argc < 2) puts("usage: upper TEXT");
            else {
                char buf[MAXLINE];
                join_args(buf, sizeof(buf), argv, 1);
                sh_upper(buf);
                puts(buf);
            }
        } else if (strcmp(argv[0], "now") == 0) {
            char buf[64];
            sh_now(buf, sizeof(buf));
            puts(buf);
        } else if (strcmp(argv[0], "gcd") == 0) {
            if (argc < 3) puts("usage: gcd A B");
            else printf("%d\n", sh_gcd(atoi(argv[1]), atoi(argv[2])));
        } else if (strcmp(argv[0], "fact") == 0) {
            if (argc < 2) puts("usage: fact N");
            else {
                long f = sh_fact(atoi(argv[1]));
                if (f < 0) puts("error: N must be 0..12");
                else printf("%ld\n", f);
            }
        } else if (strcmp(argv[0], "reverse") == 0) {
            if (argc < 2) puts("usage: reverse TEXT");
            else {
                char buf[MAXLINE];
                join_args(buf, sizeof(buf), argv, 1);
                sh_reverse(buf);
                puts(buf);
            }
        } else if (strcmp(argv[0], "countfiles") == 0) {
            if (argc < 2) puts("usage: countfiles PATH");
            else {
                int n = sh_count_files(argv[1]);
                if (n < 0) puts("error");
                else printf("%d\n", n);
            }
        } else if (strcmp(argv[0], "countlines") == 0) {
            if (argc < 2) puts("usage: countlines FILE");
            else {
                long n = sh_count_lines(argv[1]);
                if (n < 0) puts("error");
                else printf("%ld\n", n);
            }
        } else if (strcmp(argv[0], "rand") == 0) {
            if (argc < 3) puts("usage: rand MIN MAX");
            else printf("%d\n", sh_rand(atoi(argv[1]), atoi(argv[2])));
        } else if (strcmp(argv[0], "read") == 0) {
            if (argc < 2) puts("usage: read FILE");
            else if (sh_readfile(argv[1]) != 0) puts("error");
        } else if (strcmp(argv[0], "write") == 0) {
            if (argc < 3) puts("usage: write FILE TEXT");
            else {
                char buf[MAXLINE];
                join_args(buf, sizeof(buf), argv, 2);
                if (sh_writefile(argv[1], buf, 0) != 0) puts("error");
            }
        } else if (strcmp(argv[0], "append") == 0) {
            if (argc < 3) puts("usage: append FILE TEXT");
            else {
                char buf[MAXLINE];
                join_args(buf, sizeof(buf), argv, 2);
                if (sh_writefile(argv[1], buf, 1) != 0) puts("error");
            }
        } else {
            pid_t pid = fork();
            if (pid == 0) {
                execvp(argv[0], argv);
                perror("execvp");
                _exit(127);
            } else if (pid > 0) {
                int status;
                waitpid(pid, &status, 0);
            } else {
                perror("fork");
            }
        }
    }
    return 0;
}
