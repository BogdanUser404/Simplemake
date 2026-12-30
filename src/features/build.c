#include "features.h"
#include <stdio.h>
#include "../config.h"
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int build(profile profle){

	if (profle==MODE_ROOT){
		#ifdef ПАСХАЛКА3
			fprintf(stderr, "ТЫ ЧЁ ЕБЛАН ПЕРЕДАВАТЬ --root в BUILD??\n");
			return 1;
		#endif
		fprintf(stderr, "Mode --root not supported in build\n");
		return 1;
	}

	config config = {0};
	system("mkdir -p .build/bin");
	system("mkdir -p .build/hooks");


	if (access("hooks/build.c", F_OK) == 0) {
		int error = system("gcc hooks/build.c -o .build/hooks/build -O2");
		if (error != 0){
			fprintf(stderr, "hooks/build.c building error!\n");
			free_config(&config);
			return 1;
		}
		error = system("./.build/hooks/build");
		if (error != 0){
			printf("build.c running Error!");
			free_config(&config);
			return 2;
		}
	}
	if (access("workspace", F_OK) == 0){
		workspace workspace;
		if (parse_workspace(&workspace)){
			char buf[1024];
			for (int i = 0;i < workspace.projects.count; i++){
				int n = snprintf(buf, sizeof(buf), "cd \"%s\" && simplemake --build", workspace.projects.items[i]);
				if (n < 0 || n >= sizeof(buf)){
					free_workspace(&workspace);
					free_config(&config);
					return 1;
				}
				else{
					if(system(buf)){
						free_workspace(&workspace);
						free_config(&config);
						return 1;
					}
				}
			}
			free_workspace(&workspace);
			goto POSTBUILD;
		}
		else{
			fprintf(stderr, "Workspace parsing error!\n");
		}
	}

	bool res = parse_config("build", &config);
	if (!res){
		return 3;
	}

	bool isshared = false;
	bool isstatic = false;

	switch (config.type) {
		case TYPE_BIN:{
			break;
		}
		case TYPE_SHARED:{
			isshared = true;
			system("mkdir -p .build/lib");
			break;
		}

		case TYPE_STATIC:{
			isstatic = true;
			system("mkdir -p .build/lib");
			break;
		}
	}
	if (config.git_libs.count > 0) {
		system("mkdir -p ~/.cache/simplemake");
		for (int i = 0; i < config.git_libs.count; i++) {
			char buf[4096];
			snprintf(buf, sizeof(buf),
				"hash=$(printf '%%s' \"%s\" | sha256sum | cut -d' ' -f1) && "
				"dir=~/.cache/simplemake/\"$hash\" && "
				"if [ -d \"$dir\" ]; then "
					"(cd \"$dir\" && old=$(git rev-parse HEAD) && git pull -q && "
					"if [ \"$old\" != \"$(git rev-parse HEAD)\" ]; then simplemake --install; fi); "
				"else "
					"git clone --depth 1 \"%s\" \"$dir\" && "
					"(cd \"$dir\" && simplemake --install); "
				"fi",
				config.git_libs.items[i],
				config.git_libs.items[i]
			);

			if (system(buf) != 0) {
				fprintf(stderr, "Failed to install git_lib: %s\n", config.git_libs.items[i]);
				return 1;
			}
		}
	}

	char *cmd = NULL;
	size_t size = 0;
	FILE *stream = open_memstream(&cmd, &size);

	if (profle == PROFILE_NONE){
		fprintf(stream, "%s -O2 -std=%s %s ", config.compiler, config.standard, config.flags);
	}
	if (profle == PROFILE_DEBUG){
		if (config.debug.flags != NULL){
			fprintf(stream, "%s -O0 -std=%s %s ", config.compiler, config.standard , config.debug.flags);
		}
		else{
			fprintf(stream, "%s -O0 -std=%s %s ", config.compiler, config.standard, config.flags);
		}
		for (int i = 0;i < config.debug.defines.count; i++){
			fprintf(stream, "-D%s ", config.debug.defines.items[i]);
		}
	}
	if (profle == PROFILE_RELEASE){
		if (config.release.flags != NULL){
			fprintf(stream, "%s -O2 -std=%s %s ", config.compiler, config.standard, config.release.flags);
		}
		else{
			fprintf(stream, "%s -O2 -std=%s %s ", config.compiler, config.standard, config.flags);
		}
		for (int i = 0;i < config.release.defines.count; i++){
			fprintf(stream, "-D%s ", config.release.defines.items[i]);
		}
	}

	if (isshared) {
		fprintf(stream, " -shared -fPIC ");
	}
	if (isstatic) {
		fprintf(stream, " -c -fPIC ");
	}


	if (config.web_headers.count > 0){
		system("mkdir -p .build/web_headers");
		fprintf(stream, "-isystem \".build/web_headers\" ");
	}
	char buf[4096];
	for (int i = 0;i < config.web_headers.count; i++){
		snprintf(buf, sizeof(buf), "%s \"%s\"","wget -nc -P .build/web_headers", config.web_headers.items[i]); 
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
	fprintf(stream, "-I$HOME/.local/include ");
	for (int i = 0;i < config.sources.count; i++){
		fprintf(stream, "%s ", config.sources.items[i]);
	}
	if (!isstatic){
		for (int i = 0; i < config.lib_dirs.count; i++){
			fprintf(stream, "-L\"%s\" ", config.lib_dirs.items[i]);
		}
		fprintf(stream, "-L$HOME/.local/lib ");
		for (int i = 0; i < config.libs.count; i++){
			fprintf(stream, "-l\"%s\" ", config.libs.items[i]);
		}
	}

	if (isshared){
		fprintf(stream, "-o .build/lib/%s.so", config.name);
	}
	else if (isstatic) {
		fprintf(stream, "&& rm -f .build/lib/%s.a && ar rcs .build/lib/%s.a *.o && rm -f *.o", config.name, config.name);
	}
	else{
		fprintf(stream, "-o .build/bin/%s", config.name);
	}
	fclose(stream);
	#ifdef DEBUG
		printf("[DEBUG] run: %s\n", cmd);
	#endif


	int err = system(cmd);
	free(cmd);
	if (err) {
		fprintf(stderr, "Compilation failed!\n");
		return 1;
	}

	POSTBUILD:
	free_config(&config);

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
