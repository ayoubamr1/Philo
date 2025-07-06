#include "../philosophers.h"

pthread_mutex_t mutex;
int mails = 0;

void	*routine(void *arg)
{
	int i = 0;
	while (i < 10000000)
	{
		pthread_mutex_lock(&mutex);
		mails++;
		i++;
		pthread_mutex_unlock(&mutex);
	}
}

int main()
{
	pthread_t th[5];
	int i = 0;
	pthread_mutex_init(&mutex, NULL);
	while (i < 5)
	{
		if (pthread_create(&th[i], NULL, &routine, NULL) != 0)
		{
			perror("failled to creat thread\n");
				return (1);
			}
		printf("thread %d has started execution\n", i);
		i++;
	}
	i = 0;
	while (i < 5)
	{
		if (pthread_join(th[i], NULL) != 0)
			return (2);
		printf("thread %d has finished execution\n", i);
		i++;
	}
	pthread_mutex_destroy(&mutex);
	printf("number of mails : %d\n", mails);
}