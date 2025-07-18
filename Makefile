NAME = philo

SRC = main.c \
	  parse.c \
	  philos.c \
	  utils.c \
	  init_data.c \
	  actions.c \
	  
OBJS = ${SRC:.c=.o}

CFLAGS =  -g3 -fsanitize=thread -Wall -Wextra -Werror 
#-g3 -fsanitize=address
CC = cc #-g -pthread
#-g3 -fsanitize=thread
HEADER = philosophers.h

all : $(NAME)

$(NAME) : $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o : %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean :
		rm -f $(OBJS)

fclean : clean
		rm -f $(NAME)

re : fclean all

.PHONY : clean