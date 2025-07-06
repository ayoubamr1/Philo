#include "../philosophers.h"

int fuel = 0;
pthread_mutex_t mutexFuel;
pthread_cond_t	condFuel;
void	*fuel_filling(void *arg)
{
	int i = 0;
	while (i < 6)
	{
		pthread_mutex_lock(&mutexFuel);
		fuel+=30;
		printf("fillind fuel ...%d\n", fuel);
		pthread_mutex_unlock(&mutexFuel);
		pthread_cond_broadcast(&condFuel);
		sleep(1);
		i++;
	}
}

void	*car(void *arg)
{
	pthread_mutex_lock(&mutexFuel);
	while (fuel < 40)
	{
		printf("no fuel. waiting...\n");
		pthread_cond_wait(&condFuel, &mutexFuel);
	}
	fuel-=40;
	printf("got fuel now left : %d\n", fuel);
	pthread_mutex_unlock(&mutexFuel);
}

int main ()
{
	int i;
	pthread_t th[6];
	pthread_mutex_init(&mutexFuel, NULL);
	pthread_cond_init(&condFuel, NULL);
	i = 0;
	while (i < 6)
	{
		if (i == 4 || i == 5)
		{
			if (pthread_create(&th[i], NULL, &fuel_filling, NULL) != 0)
			{
				perror("failed to creat thread");
			}
		}
		else
		{
			if (pthread_create(&th[i], NULL, &car, NULL) != 0)
			{
				perror("failled to creat thread");
			}
		}
		i++;
	}
	i = 0;
	while (i < 6)
	{
		if (pthread_join(th[i], NULL) != 0)
			perror("failled to joind thread");
		i++;
	}
	pthread_mutex_destroy(&mutexFuel);
	pthread_cond_destroy(&condFuel);
	return (0);
}