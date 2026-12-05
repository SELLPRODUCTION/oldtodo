// proc_run — fork/execvp argv capture / захопити вивід fork/execvp за argv
// Libraries
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
// Scripts
#include "platform/drivers/linux/process/functions/proc_run/proc_run.h"
SellStatus proc_run(const char *const argv[], char *out, size_t outsz, int *exitcode) {
    if (!argv || !argv[0] || !out || outsz == 0) return SDK_ERR_INVALID;
    out[0] = 0;
    if (exitcode) *exitcode = -1;
    int fd[2];
    if (pipe(fd) != 0) return SDK_ERR_IO;
    pid_t pid = fork();
    if (pid < 0) { close(fd[0]); close(fd[1]); return SDK_ERR_IO; }
    if (pid == 0) {
        close(fd[0]);
        dup2(fd[1], 1);
        dup2(fd[1], 2);
        close(fd[1]);
        execvp(argv[0], (char *const *)argv);
        _exit(127);
    }
    close(fd[1]);
    size_t total = 0;
    char drain[4096];
    for (;;) {
        char *dst = total < outsz - 1 ? out + total : drain;
        size_t cap = total < outsz - 1 ? outsz - 1 - total : sizeof drain;
        ssize_t n = read(fd[0], dst, cap);
        if (n <= 0) break;
        if (dst == out) total += (size_t)n;
    }
    out[total] = 0;
    close(fd[0]);
    int status = 0;
    waitpid(pid, &status, 0);
    if (exitcode) *exitcode = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
    return SDK_OK;
}