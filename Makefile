CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O0
OBJS = main.o data.o sort_basic.o sort_group2.o sort_group3.o sort_group4.o report.o
TARGET = sorts

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f *.o $(TARGET) $(TARGET).exe

.PHONY: all run clean
