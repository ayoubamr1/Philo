#include "../philosophers.h"

int thread = 0;
pthread_mutex_t mutex;
void*	fun()
{
	int value = (rand() % 6) + 1;
	int	*result = malloc(sizeof(int));
	*result = value;
	printf("adress of result in function : %p\n", result);
	return (void*) result;
}
int main ()
{
	int	*res;
	srand(time(NULL));
	pthread_t th;
	if (pthread_create(&th, NULL, &fun, NULL) != 0)
		return (1);
	if (pthread_join(th, (void**) &res) != 0)
		return (2);
	printf("adress of result in main : %p\n", res);
	printf("result : %d\n", *res); 
}
