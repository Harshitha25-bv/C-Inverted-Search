CC = gcc
CFLAGS = -Wall -Wextra -g
SRC = main.c validation.c create_DB.c display_DB.c search.c save_DB.c update_DB.c free_db.c
OBJ = $(SRC:.c=.o)

inverted: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o inverted

%.o: %.c inverted.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) inverted
