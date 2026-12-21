#include "../inc/nm.h"
#include <inttypes.h>

static int	cmp_symbols(const void *a, const void *b) {
	const t_sym	*sa = (const t_sym *)a;
	const t_sym	*sb = (const t_sym *)b;

	if (sb->name == NULL)
		return sa->name != NULL;
	if (sa->name == NULL)
		return -1;
	if (*sb->name == '\0')
		return *sa->name != '\0';
	if (*sa->name == '\0')
		return -1;
	return strcoll(sa->name, sb->name);
}

static void	print_syms(t_sym *syms, size_t count, bool is_64) {
	qsort(syms, count, sizeof(t_sym), cmp_symbols);
	
	for (size_t i = 0; i < count; i++) {
		bool is_undef = (syms[i].type_char == 'U'
			|| syms[i].type_char == 'w'
			|| syms[i].type_char == 'v');

		if (is_64) {
			if (is_undef)
				printf("                 %c %s\n", syms[i].type_char, syms[i].name);
			else
			    printf("%016" PRIx64 " %c %s\n", syms[i].value, syms[i].type_char, syms[i].name);
		} else {
			if (is_undef)
				printf("         %c %s\n", syms[i].type_char, syms[i].name);
			else
				printf("%08x %c %s\n", (uint32_t)syms[i].value, syms[i].type_char, syms[i].name);
		}
	}
}

static char	classify_section(uint32_t sh_type, uint64_t sh_flags) {
	bool	has_contents = (sh_type != SHT_NOBITS);

	if (sh_flags & SHF_EXECINSTR)
		return 't';
	if (has_contents && (sh_flags & SHF_ALLOC)) {
		if (!(sh_flags & SHF_WRITE))
			return 'r';
		return 'd';
	}
	if (!has_contents)
		return 'b';
	if (!(sh_flags & SHF_WRITE))
		return 'n';
	return '?';
}

static char	get_sym_type_32(const Elf32_Sym *sym, const Elf32_Shdr *shdr, uint16_t shnum) {
	uint8_t	bind = ELF32_ST_BIND(sym->st_info);
	uint8_t	type = ELF32_ST_TYPE(sym->st_info);
	char	c;

	if (sym->st_shndx == SHN_COMMON)
		return 'C';
	if (sym->st_shndx == SHN_UNDEF) {
		if (bind == STB_WEAK)
			return (type == STT_OBJECT || type == STT_COMMON) ? 'v' : 'w';
		return 'U';
	}
	if (type == STT_GNU_IFUNC)
		return 'i';
	if (bind == STB_GNU_UNIQUE)
		return 'u';
	if (bind == STB_WEAK)
		return (type == STT_OBJECT || type == STT_COMMON) ? 'V' : 'W';
	if (bind != STB_LOCAL && bind != STB_GLOBAL)
		return '?';
	if (sym->st_shndx == SHN_ABS)
		return (bind == STB_LOCAL) ? 'a' : 'A';
	if (sym->st_shndx >= shnum)
		return '?';

	const Elf32_Shdr *sec = &shdr[sym->st_shndx];
	c = classify_section(sec->sh_type, sec->sh_flags);
	if (bind == STB_LOCAL || c == '?')
		return c;
	return (char)(c - 32);
}

static char	get_sym_type_64(const Elf64_Sym *sym, const Elf64_Shdr *shdr, uint16_t shnum) {
	uint8_t	bind = ELF64_ST_BIND(sym->st_info);
	uint8_t	type = ELF64_ST_TYPE(sym->st_info);
	char	c;

	if (sym->st_shndx == SHN_COMMON)
		return 'C';
	if (sym->st_shndx == SHN_UNDEF) {
		if (bind == STB_WEAK)
			return (type == STT_OBJECT || type == STT_COMMON) ? 'v' : 'w';
		return 'U';
	}
	if (type == STT_GNU_IFUNC)
		return 'i';
	if (bind == STB_GNU_UNIQUE)
		return 'u';
	if (bind == STB_WEAK)
		return (type == STT_OBJECT || type == STT_COMMON) ? 'V' : 'W';
	if (bind != STB_LOCAL && bind != STB_GLOBAL)
		return '?';
	if (sym->st_shndx == SHN_ABS)
		return (bind == STB_LOCAL) ? 'a' : 'A';
	if (sym->st_shndx >= shnum)
		return '?';

	const Elf64_Shdr *sec = &shdr[sym->st_shndx];
	c = classify_section(sec->sh_type, sec->sh_flags);
	if (bind == STB_LOCAL || c == '?')
		return c;
	return (char)(c - 32);
}

static bool	process_symbols_32(const void *map, const char *file, const Elf32_Ehdr *ehdr, const Elf32_Shdr *shdr, const Elf32_Shdr	*sym_shdr, const Elf32_Shdr	*str_shdr) {
	const Elf32_Sym	*raw_syms = (const Elf32_Sym *)((const char *)map + sym_shdr->sh_offset);
	const char		*strtab = (const char *)map + str_shdr->sh_offset;
	size_t			total = sym_shdr->sh_size / sizeof(Elf32_Sym);
	t_sym			*syms;
	size_t			count = 0;

	syms = malloc(sizeof(t_sym) * total);
	if (!syms)
		return false;

	for (size_t i = 1; i < total; i++) {
		uint8_t st_type = ELF32_ST_TYPE(raw_syms[i].st_info);
		if (st_type == STT_FILE || st_type == STT_SECTION)
			continue;
		if (raw_syms[i].st_name >= str_shdr->sh_size) {
			fprintf(stderr, NM_ERR_FORMAT, file);
			free(syms);
			return false;
		}
		const char *name = strtab + raw_syms[i].st_name;
		size_t max_len = str_shdr->sh_size - raw_syms[i].st_name;
		if (memchr(name, '\0', max_len) == NULL) {
			fprintf(stderr, NM_ERR_FORMAT, file);
			free(syms);
			return false;
		}
		syms[count].name = (char *)name;
		if (raw_syms[i].st_shndx == SHN_COMMON)
			syms[count].value = raw_syms[i].st_size;
		else
			syms[count].value = raw_syms[i].st_value;
		syms[count].info = raw_syms[i].st_info;
		syms[count].other = raw_syms[i].st_other;
		syms[count].shndx = raw_syms[i].st_shndx;
		syms[count].type_char = get_sym_type_32(&raw_syms[i], shdr, ehdr->e_shnum);
		count++;
	}
	print_syms(syms, count, false);

	free(syms);
	return true;
}

static bool	process_symbols_64(const void *map, const char *file, const Elf64_Ehdr *ehdr, const Elf64_Shdr *shdr, const Elf64_Shdr	*sym_shdr, const Elf64_Shdr	*str_shdr) {
	const Elf64_Sym	*raw_syms = (const Elf64_Sym *)((const char *)map + sym_shdr->sh_offset);
	const char		*strtab = (const char *)map + str_shdr->sh_offset;
	size_t			total = sym_shdr->sh_size / sizeof(Elf64_Sym);
	t_sym			*syms;
	size_t			count = 0;

	syms = malloc(sizeof(t_sym) * total);
	if (!syms)
		return false;

	for (size_t i = 1; i < total; i++) {
		uint8_t st_type = ELF64_ST_TYPE(raw_syms[i].st_info);
		if (st_type == STT_FILE || st_type == STT_SECTION)
			continue;
		if (raw_syms[i].st_name >= str_shdr->sh_size) {
			fprintf(stderr, NM_ERR_FORMAT, file);
			free(syms);
			return false;
		}
		const char *name = strtab + raw_syms[i].st_name;
		size_t max_len = str_shdr->sh_size - raw_syms[i].st_name;
		if (memchr(name, '\0', max_len) == NULL) {
			fprintf(stderr, NM_ERR_FORMAT, file);
			free(syms);
			return false;
		}
		syms[count].name = (char *)name;
		if (raw_syms[i].st_shndx == SHN_COMMON)
			syms[count].value = raw_syms[i].st_size;
		else
			syms[count].value = raw_syms[i].st_value;
		syms[count].info = raw_syms[i].st_info;
		syms[count].other = raw_syms[i].st_other;
		syms[count].shndx = raw_syms[i].st_shndx;
		syms[count].type_char = get_sym_type_64(&raw_syms[i], shdr, ehdr->e_shnum);
		count++;
	}
	print_syms(syms, count, true);

	free(syms);
	return true;
}

bool	extract_and_print_32(const void *map, size_t size, char *file, const Elf32_Ehdr	*ehdr, const Elf32_Shdr *shdr) {
	const Elf32_Shdr	*sym_shdr = NULL;
	const Elf32_Shdr	*str_shdr = NULL;

	for (uint16_t i = 0; i < ehdr->e_shnum; i++) {
		if (shdr[i].sh_type == SHT_SYMTAB) {
			sym_shdr = &shdr[i];
			break;
		}
	}
	if (!sym_shdr) {
		fprintf(stderr, NM_ERR_NOSYM, file);
		return true;
	}
	if (sym_shdr->sh_link >= ehdr->e_shnum
		|| shdr[sym_shdr->sh_link].sh_type != SHT_STRTAB) {
		fprintf(stderr, NM_ERR_FORMAT, file);
		return false;
	}
	str_shdr = &shdr[sym_shdr->sh_link];
	if (sym_shdr->sh_entsize != sizeof(Elf32_Sym)
		|| sym_shdr->sh_offset > size
		|| sym_shdr->sh_size > size - sym_shdr->sh_offset
		|| str_shdr->sh_offset > size
		|| str_shdr->sh_size > size - str_shdr->sh_offset) {
		fprintf(stderr, NM_ERR_FORMAT, file);
		return false;
	}
	
	return process_symbols_32(map, file, ehdr, shdr, sym_shdr, str_shdr);
}

bool	extract_and_print_64(const void *map, size_t size, char *file, const Elf64_Ehdr *ehdr, const Elf64_Shdr *shdr) {
	const Elf64_Shdr	*sym_shdr = NULL;
	const Elf64_Shdr	*str_shdr = NULL;

	for (uint16_t i = 0; i < ehdr->e_shnum; i++) {
		if (shdr[i].sh_type == SHT_SYMTAB) {
			sym_shdr = &shdr[i];
			break;
		}
	}
	if (!sym_shdr) {
		fprintf(stderr, NM_ERR_NOSYM, file);
		return true;
	}
	if (sym_shdr->sh_link >= ehdr->e_shnum
		|| shdr[sym_shdr->sh_link].sh_type != SHT_STRTAB) {
		fprintf(stderr, NM_ERR_FORMAT, "file");
		return false;
	}
	str_shdr = &shdr[sym_shdr->sh_link];
	if (sym_shdr->sh_entsize != sizeof(Elf64_Sym)
		|| sym_shdr->sh_offset > size
		|| sym_shdr->sh_size > size - sym_shdr->sh_offset
		|| str_shdr->sh_offset > size
		|| str_shdr->sh_size > size - str_shdr->sh_offset) {
		fprintf(stderr, NM_ERR_FORMAT, file);
		return false;
	}

	return process_symbols_64(map, file, ehdr, shdr, sym_shdr, str_shdr);
}