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


int build(){
	config config;
	char *cmd = NULL;
	size_t size = 0;
	FILE *stream = open_memstream(&cmd, &size);
	system("mkdir -p .build/bin");
	system("mkdir -p .build/hooks");

	if (access("hooks/build.c", F_OK) == 0) {
		int error = system("gcc hooks/build.c -o .build/hooks/build -O2");
		if (error != 0){
			fprintf(stderr, "hooks/build.c building error!\n");
			return 1;
		}
		error = system("./.build/hooks/build");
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
		fprintf(stream, "-I%s ", config.includes.items[i]);
	}
	for (int i = 0;i < config.sources.count; i++){
		fprintf(stream, "%s ", config.sources.items[i]);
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
	if (access("hooks/postbuild.c", F_OK) == 0) {
		int error = system("gcc hooks/postbuild.c -o .build/hooks/postbuild -O2");
		if (error != 0){
			fprintf(stderr, "hooks/postbuild.c building error!\n");
			return 1;
		}
		error = system("./.build/hooks/postbuild");
		if (error != 0){
			fprintf(stderr, "hooks/postbuild.c running Error!");
			return 2;
		}
	}

	return 0;
}

int run(int argc, char **argv) {
	int err = build();
	if (err) {
		return err;
	}

	config config;
	if (!parse_config("build", &config)) {
		return 3;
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

int test(){
	system("mkdir -p .build/test");
	int err = build();
	if (err){
		return err;
	}

	config config;
	if (!parse_config("build", &config)) {
		return 3;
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

int install(){
	int err = build();
	if(err){
		return err;
	}
	if (access("hooks/install.c", F_OK) == 0) {
		int error = system("gcc hooks/install.c -o .build/hooks/install -O2");
		if (error != 0){
			fprintf(stderr, "hooks/install.c building error!\n");
			return 1;
		}
		error = system("./.build/hooks/install");
		if (error != 0){
			printf("install.c running Error!");
			return 2;
		}
		return 0;
	}
	else{
		config config;
		parse_config("build", &config);
		char *cmd = NULL;
		size_t size = 0;
		FILE *stream = open_memstream(&cmd, &size);

		fprintf(stream, "mv .build/bin/%s ~/.local/bin/%s", config.name, config.name);
		fclose(stream);
		err = system(cmd);
		if(err){
			return err;
		}
		return 0;
	}
}

int generate_clangd(void) {
	config config;
	if (!parse_config("build", &config)) {
		return 3;
	}

	if (config.web_headers.count > 0) {
		system("mkdir -p .build/web_headers");
		char buf[4096];
		for (int i = 0; i < config.web_headers.count; i++) {
			snprintf(buf, sizeof(buf), "wget -nc -P .build/web_headers \"%s\"", config.web_headers.items[i]);
			int err = system(buf);
			if (err != 0) {
				fprintf(stderr, "Failed to download: %s\n", config.web_headers.items[i]);
				free_config(&config);
				return 4;
			}
		}
	}

	FILE *f = fopen(".clangd", "w");
	if (!f) {
		perror("fopen");
		free_config(&config);
		return 1;
	}

	fprintf(f, "# Generated by Simplemake. Do not edit manually.\nCompileFlags:\n");
	fprintf(f, "    Compiler: %s\n", config.compiler);
	fprintf(f, "    Add:\n");

	if (config.web_headers.count > 0) {
		fprintf(f, "        - -I.build/web_headers\n");
	}

	for (int i = 0; i < config.includes.count; i++) {
		fprintf(f, "        - -I%s\n", config.includes.items[i]);
	}
	fclose(f);

	FILE *cf = fopen("compile_flags.txt", "w");
	if (cf) {
		fclose(cf);
	}

	free_config(&config);
	return 0;
}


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
		printf("Simplemake v0.2\n(C) Bogdan Yachmenev\nLicense: GPLv3\n");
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