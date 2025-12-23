#ifndef MYLIB_H
#define MYLIB_H

#ifdef _WIN32
    #include <windows.h>

    typedef struct {
        PROCESS_INFORMATION pi;
        STARTUPINFO si;
    } Proc;

#else
    #include <sys/types.h>

    typedef struct {
        pid_t pid;
    } Proc;
#endif

int proc_start(const char* cmd, Proc* p);

int proc_wait(Proc* p);

#endif
