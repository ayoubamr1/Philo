
#include "../philosophers.h"

int counter = 0;
pthread_mutex_t lock;
void	*routine()
{
	int i = 0;
	while (i < 100000)
	{
		pthread_mutex_lock(&lock);
		counter++;
		pthread_mutex_unlock(&lock);
		i++;
	}
	// printf("process id : %d\n", getpid());
	// printf("test from thread\n"); 
	// sleep(2);
	// printf("ending thread\n");
}

void print_timestamp(const char *msg)
{
	struct timeval tv;
	gettimeofday(&tv, NULL);
	printf("[%ld.%03ld] %s\n", tv.tv_sec, tv.tv_usec / 1000, msg);   
}

void	*worker1(void *arg)
{
	pthread_mutex_lock(&lock);
	printf("worker 1 : acquired the lock , working... \n");
	sleep(5);
	printf("worker 1 : releasing the lock\n");
	pthread_mutex_unlock(&lock);
	return (NULL);
}

void	*worker2(void *arg)
{
	int attempts = 0;
	int	max_attempts = 10;
	
	
	while (attempts < max_attempts)
	{
		// printf("worker 2 : trying to acquire lock ... \n");
		if (!pthread_mutex_trylock(&lock))
		{
			char buffer[100];
			snprintf(buffer, sizeof(buffer), "worker 2 : acquired the lock after %d attempts\n", attempts);
			// printf("worker 2 : acquired the lock after %d attempts\n", attempts);
			print_timestamp(buffer);
			pthread_mutex_unlock(&lock);
			return (NULL);
		}
		else
		{
			char buffer[100];
			snprintf(buffer, sizeof(buffer), "worker 2 : lock is busy, attempts %d\n", attempts);
			// printf("worker 2 : lock is busy, attempts %d\n", attempts);
			print_timestamp(buffer);
			usleep(500000);
			attempts++;
		}
	}
	char buffer[100];
	snprintf(buffer, sizeof(buffer), "worker 2 : gave up after %d attemps.\n", attempts);
	print_timestamp(buffer);
	// printf("worker 2 : gave up after %d attemps.\n", attempts);
	return (NULL);
}

int main ()
{
	pthread_t th1, th2;
	pthread_mutex_init(&lock, NULL);

	pthread_create(&th1, NULL, &worker1, NULL);
	sleep(1);
	pthread_create(&th2, NULL, &worker2, NULL);

	pthread_join(th1, NULL);
	pthread_join(th2, NULL);

	// printf("final counter value : %d\n", counter);
	pthread_mutex_destroy(&lock);
}

// int main()
// {
// 	int x = 2;
// 	int pid = fork();
// 	if (pid == 0)
// 	{
// 		x++;
// 		// printf("value of x from child = %d\n", x);
// 	}
// 	printf("value of x = %d\n", x);
// 	sleep(2);
// 	if (pid != 0)
// 	{	
// 		wait(NULL);
// 	}
// }