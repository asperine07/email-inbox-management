CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = email_inbox
SRCS = main.c foundation.c insertion.c search.c sort.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c inbox.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
