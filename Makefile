CC = cc
CFLAGS = -lm -Wall -Wextra
TARGET = fishing_game
SRCS = fish.c fishing.c game_state.c inventory.c location.c main.c pole.c shop.c display.c
OBJS = $(SRCS:.c=.o)
HEADERS = fish.h fishing.h game_state.h inventory.h location.h main.h pole.h shop.h display.h

.SILENT:

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

rebuild: clean all

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean rebuild run

