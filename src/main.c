#include "../inc/nm.h"

int	main(int argc, char **argv) {
	size_t errors;

	setlocale(LC_ALL, "");
	errors = 0;
	if (argc == 1) {
		if(nm("a.out") == false) {
			errors++;
		}
	} else {
		for (int i = 1; i < argc; i++) {
		    printf("\n%s:\n", argv[i]);
			if (nm(argv[i]) == false) {
				errors++;
			}
		}
	}

	return errors;
}
