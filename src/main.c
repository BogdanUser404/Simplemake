//(C) Bogdan Yachmenev
//License GPLv3 Or Later

#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "file.h"
#include <string.h>
#include "features/features.h"

static const char HELP[] = {
	#embed "../data/help.txt"
};
static const char VERSION[] = {
	#embed "../data/version.txt"
};


int main(int argc, char **argv) {
	check();

	profile profile = PROFILE_NONE;
	if (argc>=3){
		if(!strcmp("--debug", argv[2])){
			profile = PROFILE_DEBUG;
		}
		if(!strcmp("--release", argv[2])){
			profile = PROFILE_RELEASE;
		}
		if(!strcmp("--root", argv[2])){
			profile = MODE_ROOT;
		}
	}

	if (argc < 2){
		fprintf(stderr, "Try run simplemake --help\n");
		return 1;
	}
	if (!strcmp("--help", argv[1])){
		fputs(HELP, stdout);
		return 0;
	}
	else if (!strcmp("--version", argv[1])){
		fputs(VERSION, stdout);
		return 0;
	}
	else if (!strcmp("--build", argv[1])){
		int err = build(profile);
		return err;
		
	}
	else if (!strcmp("--run", argv[1])){
		if (profile == PROFILE_NONE){
			int err = run(argc -2, argv + 2, profile);
			return err;
		}
		else{
			int err = run(argc -3, argv + 3, profile);
			return err;
		}
	}
	else if (!strcmp("--test", argv[1])){
		int err = test(profile);
		return err;
	}
	else if (!strcmp("--install", argv[1])){
		int err = install(profile);
		return err;

	}
	else if (!strcmp("--clangd", argv[1])){
		int err = generate_clangd();
		return err;
	}
	else if (!strcmp("--init", argv[1])){
		if (argc < 3){
			fprintf(stderr, "simplemake: --init requires a project name\n");
			return 1;
		}
		int err = init_project(argv[2]);
		return err;
	}
	else{
		fprintf(stderr, "Try run simplemake --help\n");
		return 1;
	}
}