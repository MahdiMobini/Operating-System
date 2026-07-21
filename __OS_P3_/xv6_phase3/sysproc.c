#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"


uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return wait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int n;

  argint(0, &n);
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if(n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64
sys_chp(void)
{
  uint64 po;
  argaddr(0, &po);
  struct child_processes child_proc;
  child_processes(&child_proc);
  copyout(myproc()->pagetable, po, (char*) &child_proc, sizeof(child_proc));
  return 0;
}

uint64
sys_rpt(void)
{
  uint64 po;
  argaddr(0, &po);
  struct report_traps traps;
  report_traps(&traps);
  copyout(myproc()->pagetable, po, (char*) &traps, sizeof(traps));
  
  return 0;
}

uint64
sys_cth(void)
{
  uint64 func_ptr, arg_ptr, stack;
  argaddr(0, (uint64 *)&func_ptr);
  argaddr(1, (uint64 *)&arg_ptr);
  argaddr(2, (uint64 *)&stack);
  // void *(*func_ptr)(void *) = (void *(*)(void *))(uint64)func_ptr_addr;
  // void *arg_ptr = (void *)(uint64)arg_ptr_addr;
  return create_thread((void *)func_ptr, (void *)arg_ptr, (void *)stack);



}

uint64
sys_jth(void)
{
  uint64 id;
  argaddr(0, &id);
  join_thread(myproc()->current_thread, id);
  return 0;
}

uint64
sys_sth(void)
{
  printf("hello3\n");
  return 0;
}

uint64
sys_cpu_usage(void)
{
  uint64 p;
  argaddr(0, &p);
  struct proc_info po;
  calcu_usage(&po);
  copyout(myproc()->pagetable, p, (char*) &po, sizeof(po));
  return 0;
}

uint64
sys_top(void){
  uint64 t;
  argaddr(0, &t);
  struct top to;
  total_usages(&to);
  // printf("number of processes: %d\n", t.count);
  //   printf("PID\t\tPPID\t\tSTATE\t\tNAME\t\tSTART\t\tUSAGE\n");
  //   // int index = 0;

  //   for(int i = 0; i < t.count; i++){
  //       // index = max_finder(&t);
  //       printf("%d\t\t", to.processes[i].pid);
  //       printf("%d\t\t", to.processes[i].ppid);
  //       switch (to.processes[i].state){
  //           case UNUSED:
  //               printf("UNUSED\t\t");
  //               break;
  //           case USED:
  //               printf("USED\t\t");
  //               break;
  //           case SLEEPING:
  //               printf("SLEEPING\t\t");
  //               break;
  //           case RUNNABLE:
  //               printf("RUNNABLE\t\t");
  //               break;
  //           case RUNNING:
  //               printf("RUNNING\t\t");
  //               break;  
  //           default:
  //               printf("ZOMBIE\t\t");
  //               break;
  //       }
  //       printf("%s\t\t", to.processes[i].name);
  //       printf("%d\t\t", to.processes[i].usage.start_tick);
  //       printf("%d\n", to.processes[i].usage.sum_of_ticks);
  //       to.processes[index].usage.sum_of_ticks = 0;
  //   }    
  copyout(myproc()->pagetable, t, (char*) &to, sizeof(to));
  return 0;
}

uint64
sys_set_quota(void){
  uint64 p;
  argaddr(0, &p);
  uint64 q;
  argaddr(1, &q);
  cpu_set_quota(p, q);
  return 0;
}
uint64
sys_fork2(void){
  uint64 l;
  argaddr(0, &l);
  int pid = fork2(l);
  return pid;
}