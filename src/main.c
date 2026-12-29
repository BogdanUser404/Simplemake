//(C) Bogdan Yachmenev
//License GPLv3 Or Later

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "file.h"
#include <string.h>
#include "features/features.h"

int main(int argc, char **argv) {
	check();
	if (argc < 2){
		fprintf(stderr, "Try run simplemake --help");
		return 1;
	}
	if (!strcmp("--help", argv[1])){
		printf("Usage:\n simplemake --build - Build project\n simplemake --init <NAME> - Init project\n simplemake --help - Show this message\n simplemake --version - Show version\n simplemake --run - Run\n simplemake --test - Run Tests\n simplemake --install - Install the project.\n simplemake --clangd - Generate clangd");
	}
	if (!strcmp("--version", argv[1])){
		printf("Simplemake v0.3\n(C) Bogdan Yachmenev\nLicense: GPLv3\n");
	}
	if (!strcmp("--build", argv[1])){
		int err = build();
		return err;
	}
	if (!strcmp("--run", argv[1])){
		int err = run(argc -2, argv +2);
		return err;
	}
	if (!strcmp("--test", argv[1])){
		int err = test();
		return err;
	}
	if (!strcmp("--install", argv[1])){
		int err = install();
		return err;
	}
	if (!strcmp("--clangd", argv[1])){
		int err = generate_clangd();
		return err;
	}
	if (!strcmp("--init", argv[1])){
		if (argc < 3){
			fprintf(stderr, "simplemake: --init requires a project name\n");
			return 1;
		}
		int err = init_project(argv[2]);
		return err;
	}
}