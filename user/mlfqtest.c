#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static char *states[] = {
  "UNUSED", "USED", "SLEEPING", "RUNNABLE", "RUNNING", "ZOMBIE"
};

// same table as ps, printed by the calling process itself
static void
print_table(char *label)
{
  struct pinfo procs[16];
  int n = getprocs(procs, 16);
  if (n < 0) {
    printf("getprocs failed\n");
    return;
  }
  printf("\n--- %s (tick %d) ---\n", label, uptime());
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
}

// First child: runs alone in Q3 (FCFS) and prints tables while the
// other children wait.
static void
observer(int t0)
{
  volatile int sum = 0;

  printf("observer pid=%d started at tick %d\n", getpid(), uptime());
  int p1 = 0, p2 = 0;
  for (;;) {
    int now = uptime();
    if (now >= t0 + 1000)
      break;
    if (!p1 && now >= t0 + 400) {
      print_table("Snapshot 1: others have waited ~400 ticks in Q3");
      p1 = 1;
    }
    if (!p2 && now >= t0 + 850) {
      print_table("Snapshot 2: others waited 800+ ticks, now in Q2");
      p2 = 1;
    }
    sum++;
  }
}

// Other children: run in Q2 (approximate SJF) until the same deadline.
static void
worker(int idx, int burst, int deadline)
{
  volatile int counter = 0;

  while (uptime() < deadline)
    counter++;
  printf("worker %d: pid=%d burst=%d counter=%d\n",
         idx, getpid(), burst, counter);
}

int
main(int argc, char *argv[])
{
  int bursts[4] = { 2, 3, 6, 9 };
  int t0 = uptime();
  int deadline = t0 + 1300;

  for (int i = 0; i < 4; i++) {
    int pid = fork();
    if (pid < 0) {
      printf("mlfqtest: fork failed\n");
      exit(1);
    }
    if (pid == 0) {
      if (i == 0)
        observer(t0);
      else
        worker(i, bursts[i], deadline);
      exit(0);
    }
    if (i > 0)
      setsched(pid, bursts[i], 90);
  }

  print_table("Step 0: right after fork (init/sh in Q1, new processes in Q3)");

  while (wait(0) > 0)
    ;

  print_table("Final: all children exited");
  exit(0);
}
