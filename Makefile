CC = gcc
CFLAGS = -Wall
LDFLAGS = -lmingw32 -lSDL2main -lSDL2 -lSDL2_image

SRC = src/main.c
OUT = main.exe

all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

run: $(OUT)
	./$(OUT)

clean:
	rm -f $(OUT)
