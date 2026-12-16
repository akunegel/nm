#include "../inc/nm.h"

static bool	validate_ehdr32(const Elf32_Ehdr *ehdr, size_t size, char *file) {
	if (size < sizeof(Elf32_Ehdr) || ehdr->e_ehsize != sizeof(Elf32_Ehdr)) {
		fprintf(stderr, NM_ERR_FORMAT, file);
		return false;
	}
	if ((ehdr->e_type != ET_REL && ehdr->e_type != ET_EXEC && ehdr->e_type != ET_DYN)
		|| ehdr->e_machine != EM_386) {
		fprintf(stderr, NM_ERR_FORMAT, file);
		return false;
	}
	if (ehdr->e_shoff == 0 || ehdr->e_shnum == 0)
		return true;
	if (ehdr->e_shentsize != sizeof(Elf32_Shdr)
		|| ehdr->e_shoff > size
		|| ehdr->e_shnum > (size - ehdr->e_shoff) / sizeof(Elf32_Shdr)) {
		fprintf(stderr, NM_ERR_FORMAT, file);
		return false;
	}
	return true;
}

static bool	validate_ehdr64(const Elf64_Ehdr *ehdr, size_t size, char *file) {
	if (size < sizeof(Elf64_Ehdr) || ehdr->e_ehsize != sizeof(Elf64_Ehdr)) {
		fprintf(stderr, NM_ERR_FORMAT, file);
		return false;
	}
	if ((ehdr->e_type != ET_REL && ehdr->e_type != ET_EXEC && ehdr->e_type != ET_DYN)
		|| ehdr->e_machine != EM_X86_64) {
		fprintf(stderr, NM_ERR_FORMAT, file);
		return false;
	}
	if (ehdr->e_shoff == 0 || ehdr->e_shnum == 0)
		return true;
	if (ehdr->e_shentsize != sizeof(Elf64_Shdr)
		|| ehdr->e_shoff > size
		|| ehdr->e_shnum > (size - ehdr->e_shoff) / sizeof(Elf64_Shdr)) {
		fprintf(stderr, NM_ERR_FORMAT, file);
		return false;
	}
	return true;
}

bool	parse_elf32(void *map, size_t size, char *file) {
	const Elf32_Ehdr	*ehdr;
	const Elf32_Shdr	*shdr;

	ehdr = (const Elf32_Ehdr *)map;
	if (!validate_ehdr32(ehdr, size, file)) {
			return false;
	}
	if (ehdr->e_shoff == 0 || ehdr->e_shnum == 0) {
		fprintf(stderr, NM_ERR_NOSYM, file);
		return true;
	}
	
	shdr = (const Elf32_Shdr *)((const char *)map + ehdr->e_shoff);
	
	return extract_and_print_32(map, size, file, ehdr, shdr);
}

bool	parse_elf64(void *map, size_t size, char *file) {
	const Elf64_Ehdr	*ehdr;
	const Elf64_Shdr	*shdr;

	ehdr = (const Elf64_Ehdr *)map;
	if (!validate_ehdr64(ehdr, size, file)) {
			return false;
	}
	if (ehdr->e_shoff == 0 || ehdr->e_shnum == 0) {
		fprintf(stderr, NM_ERR_NOSYM, file);
		return true;
	}
	shdr = (const Elf64_Shdr *)((const char *)map + ehdr->e_shoff);
	
	return extract_and_print_64(map, size, file, ehdr, shdr);
}