CC = gcc
CFLAGS = -Wall -Wextra -Werror
SRC = src/main.c src/nm.c src/parse.c src/print.c
OBJ = $(SRC:.c=.o)
EXECUTABLE = ft_nm 

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) -o $(EXECUTABLE)
	@echo "push_swap : [OK✓]"


%.o: %.c 
	@$(CC) $(CFLAGS) -c $< -o @$

clean:
	@rm -f $(OBJ)
	@echo "Deleted Files : [OK✓]"

fclean: clean
	@rm -f $(EXECUTABLE)
	@echo "Deleted Executable : [OK✓]"

tests:
	@$(CC) -m32 $(CFLAGS) $(OBJ) -o /binaries/test_32

re: fclean all
