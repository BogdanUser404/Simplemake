//(C) Bogdan Yachmenev
//License GPLv3 Or Later

#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "file.h"
#include <string.h>
#include "features/features.h"

int main(int argc, char **argv) {
	check();
	if (argc < 2){
		fprintf(stderr, "Try run simplemake --help\n");
		return 1;
	}
	if (!strcmp("--help", argv[1])){
		printf("Usage:\n simplemake --build - Build project\n simplemake --build --debug - Build Project in Debug mode \n simplemake --build --release - Build Project in Release mode\n \n simplemake --init <NAME> - Init project\n simplemake --help - Show this message\n simplemake --version - Show version\n \n simplemake --run - Run\n simplemake --run --debug - Run in Debug mode \n simplemake --run --release - Run in release mode \n \n simplemake --test - Run Tests\n simplemake --test --debug - Run Tests in Debug mode \n simplemake --test --release - Run Tests in Release mode\n \n simplemake --install - Install the project.\n simplemake --install --root - Install the project to /usr/local/bin.\n \n simplemake --clangd - Generate clangd\n");
		return 0;
	}
	if (!strcmp("--version", argv[1])){
		printf("Simplemake v0.3.1\n(C) Bogdan Yachmenev\nLicense: GPLv3\n");
		return 0;
	}
	if (!strcmp("--build", argv[1])){
		if (argc<3){
			int err = build(PROFILE_NONE);
			return err;
		}
		else{
			if (!strcmp("--debug", argv[2])){
				int err = build(PROFILE_DEBUG);
				return err;
			}
			if (!strcmp("--release", argv[2])){
				int err = build(PROFILE_RELEASE);
				return err;
			}
			else{
				fprintf(stderr, "Unknow mode %s\n", argv[2]);
				return 6;
			}
		}
		
	}
	if (!strcmp("--run", argv[1])){
		if (argc<3){
			int err = run(argc -2, argv +2, PROFILE_NONE);
			return err;
		}
		else{
			if (!strcmp("--debug", argv[2])){
				int err = run(argc -3, argv +3, PROFILE_DEBUG);
				return err;
			}
			if (!strcmp("--release", argv[2])){
				int err = run(argc -3, argv +3, PROFILE_RELEASE);
				return err;
			}
			else{
				int err = run(argc -2, argv +2, PROFILE_NONE);
				return err;
			}
		}
	}
	if (!strcmp("--test", argv[1])){
		if (argc<3){
			int err = test(PROFILE_NONE);
			return err;
		}
		else{
			if (!strcmp("--debug", argv[2])){
				int err = test(PROFILE_DEBUG);
				return err;
			}
			if (!strcmp("--release", argv[2])){
				int err = test(PROFILE_RELEASE);
				return err;
			}
			else{
				fprintf(stderr, "Unknow mode %s\n", argv[2]);
				return 6;
			}
		}
		
	}
	if (!strcmp("--install", argv[1])){
		if (argc<3){
			int err = install(0);
			return err;
		}
		else{
			if (!strcmp("--root", argv[2])){
				int err = install(1);
				return err;
			}
			else{
				fprintf(stderr, "Unknow mode %s\n", argv[2]);
				return 6;
			}
		}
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

	else{
		fprintf(stderr, "Unknow argument, try simplemake --help\n");
		return 1;
	}
}