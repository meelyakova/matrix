CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = matrix_app

SRC = main.c matrix.c fieldinfo.c tests.c
OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJ) $(TARGET)