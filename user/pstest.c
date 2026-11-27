#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static char *states[] = {
  "UNUSED", "USED", "SLEEPING", "RUNNABLE", "RUNNING", "ZOMBIE"
};

int
main(void)
{
  int pid1 = fork();
  if (pid1 == 0) {
    pause(50);
    exit(0);
  }

  int pid2 = fork();
  if (pid2 == 0) {
    pause(50);
    exit(0);
  }

  pause(5);

  struct pinfo procs[64];

  // test1
  int n1 = getprocs(procs, 2);
  printf("Test 1 (max=2): returned %d (expected 2)\n", n1);

  // test2
  int n_err = getprocs(procs, -1);
  printf("Test 2 (max=-1): returned %d (expected -1)\n", n_err);

  // test3
  int n2 = getprocs(procs, 64);
  printf("Test 3 (max=64): returned %d processes (parent PID=%d, children=%d,%d)\n",
         n2, getpid(), pid1, pid2);
  printf("PID\tPPID\tSTATE\t\tNAME\n");
  for (int i = 0; i < n2; i++) {
    char *st = (procs[i].state >= 0 && procs[i].state < 6) ? states[procs[i].state] : "UNKNOWN";
    printf("%d\t%d\t%s\t%s\n", procs[i].pid, procs[i].ppid, st, procs[i].name);
  }

  wait(0);
  wait(0);
  printf("pstest done.\n");
  exit(0);
}
