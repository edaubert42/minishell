#include "includes/parsing.h"
#include <signal.h>

int	nb_sec;

void signal_handle(int sig)
{
	nb_sec++;
	printf("Total time (sec): %d\n", nb_sec);
	alarm(1);
}

int	main()
{
	nb_sec = 0;

	signal(SIGALRM, signal_handle);
	printf("PID : %d\n", getpid());
	alarm(1);
	while (1)
	{	
		pause();
		if (nb_sec >= 10)
		{	
			printf("10sec elapsed, program is exiting...\n");
			exit(0);
		}
	}
	return (0);
}

