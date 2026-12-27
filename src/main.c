//(C) Bogdan Yachmenev
//License GPLv3 Or Later

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include "config.c"
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include "file.c"
#include <string.h>

int init_project(const char *name) {
	char cmd[4096];
	snprintf(cmd, sizeof(cmd),
		"mkdir -p \"%s/src\" && "
		"printf '#include <stdio.h>\\n\\nint main(void) {\\n\\tprintf(\"Hello, %s!\\\\n\");\\n\\treturn 0;\\n}\\n' > \"%s/src/main.c\" && "
		"printf '[project]\\nname = \"%s\"\\ncompiler = \"gcc\"\\nflags = \"-Wall -Wextra -O2\"\\nsources = [\"src/main.c\"]\\nincludes = []\\n\\n[dependencies]\\nlib_dirs = []\\nlibs = []\\nweb_headers = []\\n' > \"%s/build\" && "
		"printf '.build/\\n%s\\n*.o\\n' > \"%s/.gitignore\" && "
		"mkdir -p \"%s/src\" &&"
		"git -C \"%s\" init -q",
		name, name, name, name, name, name, name, name, name
	);

	if (system(cmd) != 0) {
		fprintf(stderr, "Failed to initialize project\n");
		return 1;
	}

	printf("Initialized project '%s'\n", name);
	return 0;
}



int build(){
	config config;
	char *cmd = NULL;
	size_t size = 0;
	FILE *stream = open_memstream(&cmd, &size);
	system("mkdir -p .build");
	system("mkdir -p .build/bin");

	if (access("build.c", F_OK) == 0) {
		int error = system("gcc build.c -o .build/build -O2");
		if (error != 0){
			printf("build.c building error!\n");
			return 1;
		}
		error = system("./.build/build");
		if (error != 0){
			printf("build.c running Error!");
			return 2;
		}
	}

	bool res = parse_config("build", &config);
	if (!res){
		return 3;
	}
	fprintf(stream, "%s %s ", config.compiler, config.flags);


	if (config.web_headers.count > 0){
		system("mkdir -p .build/web_headers");
		fprintf(stream, "-I\".build/web_headers\" ");
	}
	char buf[4096];
	for (int i = 0;i < config.web_headers.count; i++){
		snprintf(buf, sizeof(buf), "%s %s","wget -nc -P .build/web_headers", config.web_headers.items[i]); 
		int err = system(buf);
		if (err != 0){
			fprintf(stderr, "Failed to download: %s\n", config.web_headers.items[i]);
			fclose(stream);
			free(cmd);
			free_config(&config);
			return 4;
		}
	}
	
	for (int i = 0;i < config.includes.count; i++){
		fprintf(stream, "-I\"%s\" ", config.includes.items[i]);
	}
	for (int i = 0;i < config.sources.count; i++){
		fprintf(stream, "\"%s\" ", config.sources.items[i]);
	}
	for (int i = 0; i < config.lib_dirs.count; i++){
		fprintf(stream, "-L\"%s\" ", config.lib_dirs.items[i]);
	}
	for (int i = 0; i < config.libs.count; i++){
		fprintf(stream, "-l\"%s\" ", config.libs.items[i]);
	}
	fprintf(stream, "-o .build/bin/%s", config.name);

	fclose(stream);
	//printf("[BUILD] %s\n", cmd);

	int err = system(cmd);
	free(cmd);
	free_config(&config);

	if (err != 0) {
		fprintf(stderr, "Compilation failed!\n");
		return 1;
	}


	return 0;
}

int main(int argc, char **argv) {
	check();
	if (argc < 2){
		fprintf(stderr, "Try run simplemake --help\n");
		return 1;
	}
	if (!strcmp("--help", argv[1])){
		printf("Usage:\n simplemake --build - Build project\n simplemake --init <NAME> - Init project\n simplemake --help - Show this message\n simplemake --version - Show version\n");
	}
	if (!strcmp("--version", argv[1])){
		printf("Simplemake v0.1\n(C) Bogdan Yachmenev\nLicense: GPLv3");
	}
	if (!strcmp("--build", argv[1])){
		int err = build();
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