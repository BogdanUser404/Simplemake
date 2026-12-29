#include "features.h"
#include <stdio.h>
#include "../config.h"
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int init_project(const char *name) {
	char cmd[4096];
	snprintf(cmd, sizeof(cmd),
		"mkdir -p \"%s/src\" \"%s/hooks\" \"%s/test\" \"%s/inc\" && "
		"touch \"%s/hooks/.gitkeep\" \"%s/test/.gitkeep\" \"%s/inc/.gitkeep\" &&"
		"printf '#include <stdio.h>\\n\\nint main(void) {\\n\\tprintf(\"Hello, %s!\\\\n\");\\n\\treturn 0;\\n}\\n' > \"%s/src/main.c\" && "
		"printf '[project]\\nname = \"%s\"\\ncompiler = \"gcc\"\\nflags = \"-Wall -Wextra -O2\"\\nsources = [\"src/main.c\"]\\nincludes = [\"inc/\"]\\n\\n[dependencies]\\nlib_dirs = []\\nlibs = []\\nweb_headers = []\\n' > \"%s/build\" && "
		"printf '.build/\\n%s\\n*.o\\n' > \"%s/.gitignore\" && "
		"git -C \"%s\" init -q",
		name, name, name, name, name, name, name, name, name, name, name, name, name, name
	);

	if (system(cmd) != 0) {
		fprintf(stderr, "Failed to initialize project\n");
		return 1;
	}

	printf("Initialized project '%s'\n", name);
	return 0;
}