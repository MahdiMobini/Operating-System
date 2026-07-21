#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
int main(){
  if (fork() == 0)
  {
    sleep(10);
    exit(0);
  }
  
  if(fork() == 0) {
    if(fork() == 0){
      if(fork() == 0){
      sleep(10);
      exit(0);  
    }
      sleep(10);
      exit(0);  
    }
    sleep(10);
    exit(0);
  }


  if(fork() == 0) {
    if(fork() == 0){
      sleep(10);
      exit(0);  
    }
    sleep(10);
    exit(0);
  }
  sleep(2);
struct child_processes child_proc;
chp(&child_proc);
int i = child_proc.count;
printf("number of child: %d\n", child_proc.count);
  printf("PID PPID STATE NAME\n");
  for (int j = 0; j < i; j++){
    printf("%d ", child_proc.processes[j].pid);
    printf("%d ", child_proc.processes[j].ppid);
    switch (child_proc.processes[j].state){
    case UNUSED:
      printf("UNUSED");
      break;
    case USED:
      printf("USED");
      break;
    case SLEEPING:
      printf("SLEEPING");
      break;
    case RUNNABLE:
      printf("RUNNABLE");
      break;
    case RUNNING:
      printf("RUNNING");
      break;  
    default:
      printf("ZOMBIE");
      break;
    }
    printf(" %s\n",child_proc.processes[j].name);
  }
    // exit(0);
}