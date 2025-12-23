#include <stdio.h>
#include "mylib.h"

#ifdef _WIN32
    #include <windows.h>
    #define CMD "ping 127.0.0.1 -n 3"
    #define SLEEP(ms) Sleep(ms)

#else
    #include <unistd.h>
    #define CMD "ping 127.0.0.1 -c 3"
    #define SLEEP(ms) usleep(ms * 1000)
#endif

int main() {
    Proc p;

    printf("launching **%s**\n", CMD);

    if (proc_start(CMD, &p)) {

        for(int i = 0; i < 3; i++) {
            printf("main app working **%d**\n", i+1);
            SLEEP(1000);
        }

        printf("wait for finish\n");
        
        int code = proc_wait(&p);
        
        printf("exit code: %d\n", code);
    }

    else {
        printf("error!");
        return 1;
    }

    return 0;
}