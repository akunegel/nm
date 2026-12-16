#ifndef NM_H
# define NM_H

# include <stdbool.h>
# include <stddef.h>
# include <sys/stat.h>
# include <errno.h>
# include <stdio.h>
# include <fcntl.h>
# include <string.h>
# include <unistd.h>
# include <sys/mman.h>
# include <stdint.h>
# include <elf.h>
# include <stdlib.h>
# include <locale.h>

# define NM_ERR_FORMAT		"nm: error: %s: File format not recognized\n"
# define NM_ERR_NOENT		"nm: error: %s: No such file or directory\n"
# define NM_ERR_STRERROR	"nm: error: %s: %s\n"
# define NM_ERR_ISDIR		"nm: error: %s: Is a directory\n"
# define NM_ERR_NOTOBJ		"nm: error: %s: The file was not recognized as a valid object file\n"
# define NM_ERR_NOSYM		"nm: error: %s: The file contained no symbols\n"

typedef struct s_sym {
	char		*name;
	uint64_t	value;
	uint8_t		info;
	uint8_t		other;
	uint16_t	shndx;
	char		type_char;
}				t_sym;

bool	nm(char *file);
bool	parse_file(char *file);
bool	parse_elf32(void *map, size_t size, char *file);
bool	parse_elf64(void *map, size_t size, char *file);
bool	extract_and_print_64(const void *map, size_t size, char *file, const Elf64_Ehdr *ehdr, const Elf64_Shdr *shdr);
bool	extract_and_print_32(const void *map, size_t size, char *file, const Elf32_Ehdr	*ehdr, const Elf32_Shdr *shdr);
size_t	count_files(char **argv, int argc);
char	**get_files(int argc, char **argv, size_t c_files, char ***files);
char	*get_flags(int argc, char **argv);

#endif