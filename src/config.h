#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
	char **items;
	int count;
} StringArray;

typedef struct {
	char *flags;
	StringArray defines;
} Profile;
typedef enum{
	TYPE_STATIC,
	TYPE_SHARED,
	TYPE_BIN,
} bintype;

typedef struct{
	// [workspace]
	StringArray projects;
} workspace;

typedef struct {
	// [project]
	char *name;
	char *compiler;
	char *flags;
	StringArray sources;
	StringArray includes;
	bintype type;
	char *standard;

	// [profile]
	Profile debug;
	Profile release;

	// [dependencies]
	StringArray lib_dirs;
	StringArray libs;
	StringArray web_headers;
	StringArray git_libs;
} config;


bool parse_config(const char *filepath, config *cfg);
void free_config(config *cfg);
bool parse_workspace(workspace *workspacecfg);
void free_workspace(workspace *workspacecfg);

#endif