#include "../philosophers.h"

int prime[10] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29 };

void	*fun(void *arg)
{
	int index = *(int *)arg;
	printf("%d ", prime[index]);
	free(arg);
}

int main()
{
	pthread_t th[10];
	int i;

	i = 0;
	while (i < 10)
	{
		int *arg = malloc(sizeof(int));
		*arg = i;
		if (pthread_create(&th[i], NULL, &fun, arg) != 0)
			perror("failled to creat thread");
		// if (pthread_join(th[i], NULL) != 0)
		// 	perror("failled to join thread");
		i++;
	}
	i = 0;
	while (i < 10)
	{
		if (pthread_join(th[i], NULL) != 0)
			perror("failled to join thread");
		i++;
	}
}
