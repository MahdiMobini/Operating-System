#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(){
    if(fork() == 0){
        int *p = 0;
        *p = 1;
    }
    if(fork() == 0){
        int *p = 0;
        *p = 1;
    }
    sleep(2);
    struct report_traps trap;
    rpt(&trap);
    printf("number of exeptions: %d\n", trap.count);
    printf("PID PNAME scause spec stval\n");
    for(int i = 0; i < trap.count; i++){
        printf("%d %s 0x%lx 0x%lx 0x%lx\n", trap.reports[i].pid, trap.reports[i].pname, trap.reports[i].scause, trap.reports[i].spec, trap.reports[i].stval);
    }
}