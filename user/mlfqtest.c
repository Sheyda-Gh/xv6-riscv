#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static void
run_ps(const char *label)
{
  printf("\n--- %s ---\n", label);
  int pid = fork();
  if (pid < 0) {
    printf("mlfqtest: fork for ps failed\n");
    return;
  }
  if (pid == 0) {
    char *args[] = { "ps", 0 };
    exec("ps", args);
    exit(1);
  }
    int w;
  while ((w = wait(0)) != pid && w >= 0)
    ;
}

int
main(int argc, char *argv[])
{
  int nchildren = 3;

  printf("mlfqtest: spawning %d CPU-heavy children...\n", nchildren);
  for (int i = 0; i < nchildren; i++) {
    int pid = fork();
    if (pid < 0) {
      printf("mlfqtest: fork failed\n");
      exit(1);
    }
    if (pid == 0) {
       int start = uptime();
	volatile uint64 sum = 0;
	while (uptime() - start < 600) {
 	 sum++;
	}
	exit(0);
    }
  }

  run_ps("Step 0: right after fork (init/sh in Q1, new children in Q3)");

  int sleeps[3] = { 150 , 150 , 150 };
  for (int step = 1; step <= 3; step++) {
    pause(sleeps[step - 1]); 
    if (step == 1)
      run_ps("Step 1: after ~450 ticks");
    else if (step == 2)
      run_ps("Step 2: after ~900 ticks (aging promotion to Q2)");
    else
      run_ps("Step 3: after another ~850 ticks (further promotion / progress)");
  }

  while (wait(0) > 0)
    ;

  run_ps("Final: after all children exited");
  exit(0);
}
