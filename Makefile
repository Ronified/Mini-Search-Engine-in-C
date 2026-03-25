CC = gcc
CFLAGS = -Wall -Wextra -O2
SRC = src/main.c src/utils.c src/index.c src/search.c
OBJ = $(SRC:.c=.o)
EXEC = search_engine

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC) $(EXEC).exe
