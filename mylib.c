#include "mylib.h"
#include <stdlib.h>
#include <string.h>


#ifdef _WIN32
    int proc_start(const char* cmd, Proc* p) {
        *p = (Proc){0};
        p->si.cb = sizeof(p->si);
        char* cmd_copy = _strdup(cmd);

        int ok = CreateProcessA(
            NULL,
            cmd_copy,
            NULL,
            NULL,
            FALSE,
            0,
            NULL,
            NULL,
            &p->si,
            &p->pi
        );

        free(cmd_copy);

        return ok;
    }

    int proc_wait(Proc* p) {
        WaitForSingleObject(p->pi.hProcess, INFINITE);

        DWORD code = 0;
        GetExitCodeProcess(p->pi.hProcess, &code);

        CloseHandle(p->pi.hProcess);
        CloseHandle(p->pi.hThread);

        return (int)code;
    }

#else
    #include <unistd.h>
    #include <sys/wait.h>

    int proc_start(const char* cmd, Proc* p) {
        p->pid = fork();

        if (p->pid == 0) {
            execl("/bin/sh", "sh", "-c", cmd, NULL);

            exit(1);
        }

        return (p->pid > 0);
    }

    int proc_wait(Proc* p) {
        int status;
        waitpid(p->pid, &status, 0);

        return WEXITSTATUS(status);
    }

#endif