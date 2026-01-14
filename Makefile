all:
	gcc -o output main.c -lraylib -lGL -lm -lpthread -ldl -lrt -Wall -Wextra
	./output

build: output
	gcc -o output main.c -lraylib -lGL -lm -lpthread -ldl -lrt -Wall -Wextra

run:
	./output