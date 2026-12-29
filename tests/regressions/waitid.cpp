// waitid: a child that ended, one that a signal ended, one that still runs, and WNOWAIT
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    int fds[2];
    if (pipe(fds)) return 1;
    pid_t child = fork();
    if (child == 0) {
        char c;
        close(fds[1]);
        _exit(read(fds[0], &c, 1) == 0 ? 7 : 8);
    }
    close(fds[0]);
    siginfo_t info;
    info.si_pid = 5;
    if (waitid(P_PID, static_cast<id_t>(child), &info, WEXITED | WNOHANG | WNOWAIT) || info.si_pid) return 2;
    close(fds[1]);
    for (int k = 0; k < 2; ++k) {
        if (waitid(P_PID, static_cast<id_t>(child), &info, WEXITED | (k ? 0 : WNOWAIT))) return 3;
        if (info.si_signo != SIGCHLD || info.si_pid != child || info.si_code != CLD_EXITED || info.si_status != 7) return 4;
    }
    if (waitid(P_PID, static_cast<id_t>(child), &info, WEXITED) != -1 || errno != ECHILD) return 5;
    child = fork();
    if (child == 0)
        for (;;) pause();
    kill(child, SIGUSR1);
    if (waitid(P_ALL, 0, &info, WEXITED)) return 6;
    if (info.si_pid != child || info.si_code != CLD_KILLED || info.si_status != SIGUSR1) return 7;
    idtype_t none = P_ALL;
    return waitid(none, 0, &info, WEXITED) == -1 && errno == ECHILD ? 0 : 8;
}
