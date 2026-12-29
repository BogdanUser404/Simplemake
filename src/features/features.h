#ifndef FEATURES_H
#define FEATURES_H

typedef enum {
	PROFILE_NONE,
	PROFILE_DEBUG,
	PROFILE_RELEASE,
	MODE_ROOT,
} profile;


int build(profile);
int init_project(const char *name);
int run(int argc, char **argv, profile);
int test(profile);
int install(profile);
int generate_clangd();

#endif
