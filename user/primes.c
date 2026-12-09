#include "kernel/types.h"
#include "user/user.h"
void sieve(int left_fd) {
    int p;
    if (read(left_fd, &p, sizeof(int)) != sizeof(int)) {
        close(left_fd);
        exit(0);
    }
    printf("prime %d\n", p);
    int right[2];
    if (pipe(right) < 0) {
        fprintf(2, "primes: pipe failed\n");
        close(left_fd);
        exit(1);
    }
    int pid = fork();
    if (pid < 0) {
        fprintf(2, "primes: fork failed\n");
        close(left_fd);
        close(right[0]);
        close(right[1]);
        exit(1);
    }
    if (pid == 0) {
        close(left_fd);
        close(right[1]);
        sieve(right[0]);
    } else {
        close(right[0]);
        int n;
        while (read(left_fd, &n, sizeof(int)) == sizeof(int)) {
            if (n % p != 0) {
                if (write(right[1], &n, sizeof(int)) != sizeof(int)) {
                    fprintf(2, "primes: write failed\n");
                    break;
                }
            }
        }
        close(left_fd);
        close(right[1]);
        wait(0);
        exit(0);
    }
}
int main(int argc, char *argv[]) {
    int p[2];
    if (pipe(p) < 0) {
        fprintf(2, "primes: pipe failed\n");
        exit(1);
    }
    int pid = fork();
    if (pid < 0) {
        fprintf(2, "primes: fork failed\n");
        exit(1);
    }
    if (pid == 0) {
        close(p[1]);
        sieve(p[0]);
    } else {
        close(p[0]);
        for (int i = 2; i <= 35; i++) {
            if (write(p[1], &i, sizeof(int)) != sizeof(int)) {
                fprintf(2, "primes: write failed\n");
                break;
            }
        }
        close(p[1]);
        wait(0);
        exit(0);
    }
}