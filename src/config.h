#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

typedef struct {
	char **items;
	int count;
} StringArray;

typedef struct {
	char *name;
	char *compiler;
	char *flags;
	StringArray sources;
	StringArray includes;
	StringArray lib_dirs;
	StringArray libs;
	StringArray web_headers;
} config;

bool parse_config(const char *filepath, config *cfg);
void free_config(config *cfg);

#endif
