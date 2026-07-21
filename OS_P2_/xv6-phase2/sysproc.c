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