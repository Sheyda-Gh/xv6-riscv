#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAX_PROCS 64

static char *states[] = {
  "UNUSED",
  "USED",
  "SLEEPING",
  "RUNNABLE",
  "RUNNING",
  "ZOMBIE"
};

int
main(int argc, char *argv[])
{
  struct pinfo procs[MAX_PROCS];
  int n = getprocs(procs, MAX_PROCS);

  if (n < 0) {
    fprintf(2, "ps: getprocs failed\n");
    exit(1);
  }

printf("PID\tPPID\tSTATE\t\tQUEUE\tWAIT\tBURST\tCONF\tNAME\n");
  for (int i = 0; i < n; i++) {
    char *st = "UNKNOWN";
    if (procs[i].state >= 0 && procs[i].state < 6)
      st = states[procs[i].state];
  printf("%d\t%d\t%s\t%d\t%d\t%d\t%d\t%s\n",
       procs[i].pid, procs[i].ppid, st,
       procs[i].queue, procs[i].wait_ticks,
       procs[i].burst_time, procs[i].confidence,
       procs[i].name); 

  }

  exit(0);
}
