#include "../inc/nm.h"

static bool	parse_elf(void *map, size_t size, char *file) {
	unsigned char	*ident;

	if (size < EI_NIDENT) {
		fprintf(stderr, NM_ERR_FORMAT, file);
		return false;
	}

	ident = (unsigned char *)map;
	if (memcmp(ident, ELFMAG, SELFMAG) != 0 || ident[EI_VERSION] != EV_CURRENT || (ident[EI_DATA] != ELFDATA2LSB && ident[EI_DATA] != ELFDATA2MSB)) {
		fprintf(stderr, NM_ERR_FORMAT, file);
		return false;
	}

	if (ident[EI_CLASS] == ELFCLASS64) {
		return parse_elf64(map, size, file);
	} else if (ident[EI_CLASS] == ELFCLASS32) {
		return parse_elf32(map, size, file);
	}

	fprintf(stderr, NM_ERR_FORMAT, file);
	return false;
}

static int	open_and_stat(char *file, struct stat *st) {
	int			fd;

	fd = open(file, O_RDONLY);
	if (fd < 0) {
		if (errno == ENOENT) {
			fprintf(stderr, NM_ERR_NOENT, file);
		} else {
			fprintf(stderr, NM_ERR_STRERROR, file, strerror(errno));
		}
		return -1;
	}

	if (fstat(fd, st) < 0) {
		fprintf(stderr, NM_ERR_STRERROR, file, strerror(errno));
		close(fd);
		return -1;
	}

	if (S_ISDIR(st->st_mode)) {
		fprintf(stderr, NM_ERR_ISDIR, file);
		close(fd);
		return -1;
	}
	if (!S_ISREG(st->st_mode)) {
		fprintf(stderr, NM_ERR_NOTOBJ, file);
		close(fd);
		return -1;
	}
	return fd;
}

bool	nm(char *file) {
	struct stat	st;
	int			fd;
	void		*map;
	bool		ret;
	
	fd = open_and_stat(file, &st);
	if (fd < 0) {
		return false;
	}
	if (st.st_size == 0) {
		close (fd);
		return false;
	}

	map = mmap(NULL, (size_t)st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
	close (fd);
	if (map == MAP_FAILED) {
		fprintf(stderr, NM_ERR_STRERROR, file, strerror(errno));
		return false;
	}

	ret = parse_elf(map, (size_t)st.st_size, file);

	munmap(map, st.st_size);
	return ret;
}