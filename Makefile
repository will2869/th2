CFLAGS=-std=c99 -g -Wall -Wshadow --pedantic -Wvla -Werror
GCC=gcc $(CFLAGS)
EXEC = personality

TESTS = \
	inputs/input_1.txt \
	inputs/input_2.txt \
	inputs/input_3.txt \
	inputs/input_4.txt \
	inputs/input_5.txt \
	inputs/input_6.txt \
	inputs/input_7.txt \
	inputs/input_8.txt

all: main.c personality.c
	$(GCC) -o $(EXEC) main.c personality.c

test: all
	./$(EXEC) inputs/input_1.txt | diff - expected/expected_1.txt
	./$(EXEC) inputs/input_2.txt | diff - expected/expected_2.txt
	./$(EXEC) inputs/input_3.txt | diff - expected/expected_3.txt
	./$(EXEC) inputs/input_4.txt | diff - expected/expected_4.txt
	./$(EXEC) inputs/input_5.txt | diff - expected/expected_5.txt
	./$(EXEC) inputs/input_6.txt | diff - expected/expected_6.txt
	./$(EXEC) inputs/input_7.txt | diff - expected/expected_7.txt
	./$(EXEC) inputs/input_8.txt | diff - expected/expected_8.txt

clean:
	rm -f $(EXEC)
	rm -f *.o
	rm -f output_*.txt
