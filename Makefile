CC = gcc
CFLAGS = -Wall -Wextra -Werror -fPIE
SRC = src/main.c src/nm.c src/parse.c src/print.c
OBJ = $(SRC:.c=.o)
OBJ_32 = $(SRC:.c=.32.o)
EXECUTABLE = ft_nm
TEST_64 = binaries/test_64
TEST_32 = binaries/test_32

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) -o $(EXECUTABLE)
	@echo "nm : [OK✓]"

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@

%.32.o: %.c
	@$(CC) $(CFLAGS) -m32 -c $< -o $@

tests: $(TEST_64) $(TEST_32)

$(TEST_64): $(OBJ)
	@mkdir -p binaries
	@$(CC) $(CFLAGS) $(OBJ) -o $(TEST_64)
	@echo "test_64 : [OK✓]"

$(TEST_32): $(OBJ_32)
	@mkdir -p binaries
	@$(CC) $(CFLAGS) -m32 $(OBJ_32) -o $(TEST_32)
	@echo "test_32 : [OK✓]"

clean:
	@rm -f $(OBJ) $(OBJ_32)
	@echo "Deleted Files : [OK✓]"

fclean: clean
	@rm -f $(EXECUTABLE) $(TEST_64) $(TEST_32)
	@echo "Deleted Executable : [OK✓]"

re: fclean all

.PHONY: all clean fclean re tests
