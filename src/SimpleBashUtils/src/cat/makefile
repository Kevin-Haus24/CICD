CC = gcc
CFLAGS = -Wall -Wextra -Werror
TARGET = s21_cat
SRC = main.c
TEST_SRC = test_main.c
TEST_TARGET = test

all: clean $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET) $(TEST_TARGET)

debug: $(SRC)
	$(CC) $(CFLAGS) -g -o debug $(SRC)

test: $(TEST_SRC) all
	$(CC) $(CFLAGS) -o $(TEST_TARGET) $(TEST_SRC)
	./$(TEST_TARGET)
	rm test $(TARGET)

docker: $(TARGET)
	sh "../../materials/build/run.sh"

.PHONY: all clean test