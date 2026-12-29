#include "features.h"
#include <math.h>
#include <stdio.h>
#include "../config.h"
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int run(int argc, char **argv, profile profile) {
	int err = build(profile);
	if (err) {
		return err;
	}

	config config;
	if (!parse_config("build", &config)) {
		return 3;
	}

	if (config.type != TYPE_BIN){
		#ifdef ПАСХАЛКА
			fprintf(stderr, "КАК Я БЛЯ ЛИБУ БУДУ ЗАПУСКАТЬ?\n");
			return 42;
		#endif

		fprintf(stderr, "Unsupported\n");
		return 42;
	}

	char *cmd = NULL;
	size_t size = 0;
	FILE *stream = open_memstream(&cmd, &size);

	fprintf(stream, "./.build/bin/%s", config.name);
	for (int i = 0; i < argc; i++) {
		fprintf(stream, " \"%s\"", argv[i]);
	}
	fclose(stream);

	return system(cmd);
}