#include "features.h"
#include <stdio.h>
#include "../config.h"
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int run(int argc, char **argv, profile profile) {
	int err = build(profile);
	if (err) {
		return err;
	}

	workspace workspace = {0};
	config config = {0};
	if (!parse_config("build", &config) && !parse_workspace(&workspace)) {
		return 3;
	}
	free_workspace(&workspace);

	if (config.type == TYPE_STATIC){
		#ifdef ПАСХАЛКА
			fprintf(stderr, "КАК Я БЛЯ ЛИБУ БУДУ ЗАПУСКАТЬ?\n");
			return 42;
		#endif

		fprintf(stderr, "Unsupported\n");
		return 42;
	}

	if (access("hooks/run.c", F_OK) == 0) {
		int error = system("gcc hooks/run.c -o .build/hooks/run -O2");
		if (error != 0){
			fprintf(stderr, "hooks/run.c building error!\n");
			return 1;
		}
		error = system("./.build/hooks/run");
		if (error != 0){
			printf("run.c running Error!");
			return 2;
		}
		return 0;
	}

	char *cmd = NULL;
	size_t size = 0;
	FILE *stream = open_memstream(&cmd, &size);


	if (config.type == TYPE_BIN){
		fprintf(stream, "./.build/bin/%s", config.name);
	}
	else if (config.type == TYPE_SHARED){
		fprintf(stream, "./.build/bin/%s.so", config.name);
	}
	for (int i = 0; i < argc; i++) {
		fprintf(stream, " \"%s\"", argv[i]);
	}
	fclose(stream);

	return system(cmd);
}