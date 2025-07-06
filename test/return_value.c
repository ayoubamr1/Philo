#include "../philosophers.h"
#include <time.h>

void	*roll_dice()
{
	int value = (rand() % 6) + 1;
	int *result = malloc (sizeof(int));
	*result = value;
	// printf("the thread result %p\n", result);
	return ((void *) result);
}

int main ()
{
	pthread_t th[5];
	int *res[5];
	int i = 0;
	srand(time(NULL));
	while (i < 5)
	{
		if (pthread_create(&th[i], NULL, &roll_dice, NULL) != 0)
			return (1);
		i++;
	}
	i = 0;
	while (i < 5)
	{
		if (pthread_join(th[i], (void **)&res[i]) != 0)
			return (2);
		i++;
	}
	i = 0;
	while (i < 5)
	{
		printf("result : %d\n", *res[i]);
		free(res[i]);
		i++;
	}
	// printf("the main result %p\n", res);
}