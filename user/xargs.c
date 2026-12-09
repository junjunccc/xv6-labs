#include "kernel/types.h"

#include "kernel/param.h"
#include "user/user.h"
static void run_line(char *line, char *base_argv[], int base_argc) {
    char *cmd_argv[MAXARG];
    int argc = base_argc;
    for (int i = 0; i < base_argc; i++)
        cmd_argv[i] = base_argv[i];
    char *p = line;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t')
            *p++ = '\0';
        if (*p == '\0')
            break;
        if (argc >= MAXARG - 1) {
            fprintf(2, "xargs: too many arguments\n");
            exit(1);
        }
        cmd_argv[argc++] = p;
        while (*p != '\0' && *p != ' ' && *p != '\t')
            p++;
    }
    if (argc == base_argc)
        return;
    cmd_argv[argc] = 0;
    int pid = fork();
    if (pid < 0) {
        fprintf(2, "xargs: fork failed\n");
        exit(1);
    }
    if (pid == 0) {
        exec(cmd_argv[0], cmd_argv);
        fprintf(2, "xargs: exec %s failed\n", cmd_argv[0]);
        exit(1);
    } else {
        wait(0);
    }
}
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(2, "usage: xargs <command> [args...]\n");
        exit(1);
    }
    if (argc - 1 >= MAXARG) {
        fprintf(2, "xargs: too many arguments\n");
        exit(1);
    }
    char line[512];
    int len = 0;
    char ch;
    while (read(0, &ch, 1) == 1) {
        if (ch == '\n') {
            line[len] = '\0';
            run_line(line, &argv[1], argc - 1);
            len = 0;
        } else {
            if (len >= (int)sizeof(line) - 1) {
                fprintf(2, "xargs: line too long\n");
                exit(1);
            }
            line[len++] = ch;
        }
    }
    if (len > 0) {
        line[len] = '\0';
        run_line(line, &argv[1], argc - 1);
    }
    exit(0);
}