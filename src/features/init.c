#include "features.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

int init_project(const char *name) {
	char cmd[4096];
	snprintf(cmd, sizeof(cmd),
		"mkdir -p \"%s/src\" \"%s/hooks\" \"%s/test\" \"%s/inc\" && "
		"touch \"%s/hooks/.gitkeep\" \"%s/test/.gitkeep\" \"%s/inc/.gitkeep\" && "
		"printf '#include <stdio.h>\\n\\nint main(void) {\\n\\tprintf(\"Hello, %s!\\\\n\");\\n\\treturn 0;\\n}\\n' > \"%s/src/main.c\" && "
		"printf '[project]\\n"
		"name = \"%s\"\\n"
		"compiler = \"gcc\"\\n"
		"flags = \"-Wall -Wextra\"\\n"
		"sources = [\"src/*.c\"]\\n"
		"includes = [\"inc/\"]\\n"
		"type = \"bin\"\\n\\n"
		"[profile.debug]\\n"
		"flags = \"-Wall -Wextra -g\"\\n"
		"defines = [\"DEBUG\"]\\n\\n"
		"[profile.release]\\n"
		"flags = \"-Wall -Wextra -O2\"\\n"
		"defines = [\"NDEBUG\"]\\n\\n"
		"[dependencies]\\n"
		"lib_dirs = []\\n"
		"libs = []\\n"
		"web_headers = []\\n' > \"%s/build\" && "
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
