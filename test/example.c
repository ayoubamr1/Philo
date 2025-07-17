#include "../philosophers.h"


#ifndef SIZE
#define	SIZE 8
#endif

pthread_mutex_t mutex;
int mails = 0;
void	*routine()
{
	int i = 0;
	while (i < 10000000)
	{
		pthread_mutex_lock(&mutex);
		mails++;
		pthread_mutex_unlock(&mutex);
		i++;
	}
	return (NULL);
}

int main()
{
	pthread_t th[SIZE];
	int	i = 0;
	pthread_mutex_init(&mutex, NULL);

	while (i < SIZE)
	{
		pthread_create(&th[i], NULL, routine, NULL);
		printf("thread %d has created\n", i);
		i++;
	}
	i = 0;
	while (i < SIZE)
	{
		pthread_join(th[i], NULL);
		printf("thread %d has joined\n", i);
		i++;
	}
	pthread_mutex_destroy(&mutex);
	printf("mails = %d\n", mails);
}
