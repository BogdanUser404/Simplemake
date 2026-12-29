#include "features.h"
#include <stdio.h>
#include "../config.h"
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int test(profile profile){
	system("mkdir -p .build/test");
	int err = build(profile);
	if (err){
		return err;
	}

	config config;
	if (!parse_config("build", &config)) {
		return 3;
	}

	if(config.type != TYPE_BIN){
		#ifdef ПАСХАЛКА2
			fprintf(stderr, "У меня лапки,я не придумал способ тестить либы\n");
			return 24;
		#endif
		fprintf(stderr, "Unsupported\n");
		return 24;
	}

	if (access("hooks/pretest.c", F_OK) == 0) {
		int error = system("gcc hooks/pretest.c -o .build/hooks/pretest -O2");
		if (error != 0){
			fprintf(stderr, "hooks/pretest.c building error!\n");
			return 1;
		}
		error = system("./.build/hooks/pretest");
		if (error != 0){
			printf("pretest.c running Error!");
			return 2;
		}
	}

	char *cmd = NULL;
	size_t size = 0;
	FILE *stream = open_memstream(&cmd, &size);

	fprintf(stream, "cp .build/bin/%s .build/test/programm", config.name);
	fclose(stream);
	err = system(cmd);
	if(err){
		return err;
	}
	// Compile test
	int res = system(
		"mkdir -p .build/test && "
		"for f in test/*.c; do "
		"  [ -e \"$f\" ] || continue; "
		"  name=\"${f##*/}\"; "
		"  out=\".build/test/${name%.c}\"; "
		"  gcc \"$f\" -o \"$out\" && \"./$out\" || exit 1; "
		"done"
	);

	if(res){
		fprintf(stderr, "Test error!");
		return res;
	}

	if (access("hooks/posttest.c", F_OK) == 0) {
		int error = system("gcc hooks/posttest.c -o .build/hooks/posttest -O2");
		if (error != 0){
			fprintf(stderr, "hooks/posttest.c building error!\n");
			return 1;
		}
		error = system("./.build/hooks/posttest");
		if (error != 0){
			printf("posttest.c running Error!");
			return 2;
		}
	}
	return 0;
}