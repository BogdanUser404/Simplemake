//(C) Bogdan Yachmenev
//License GPLv3 Or Later

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <toml-c.h>
#pragma GCC diagnostic pop

static char *copy_str(const char *s) {
	if (!s) return NULL;
	size_t len = strlen(s);
	char *copy = malloc(len + 1);
	if (copy) {
		memcpy(copy, s, len + 1);
	}
	return copy;
}

static char *read_string_field(toml_table_t *tbl, const char *key, const char *default_val) {
	if (!tbl) return copy_str(default_val);

	toml_value_t val = toml_table_string(tbl, key);
	if (val.ok) {
		return val.u.s;
	}
	return copy_str(default_val);
}

static StringArray read_string_array(toml_table_t *tbl, const char *key) {
	StringArray result = { .items = NULL, .count = 0 };
	if (!tbl) return result;

	toml_array_t *arr = toml_table_array(tbl, key);
	if (!arr) return result;

	int len = toml_array_len(arr);
	if (len <= 0) return result;

	result.items = malloc((size_t)len * sizeof(char *));
	if (!result.items) return result;

	for (int i = 0; i < len; i++) {
		toml_value_t item = toml_array_string(arr, i);
		if (item.ok) {
			result.items[result.count++] = item.u.s;
		}
	}

	return result;
}

static void free_string_array(StringArray *arr) {
	if (!arr || !arr->items) return;
	for (int i = 0; i < arr->count; i++) {
		free(arr->items[i]);
	}
	free(arr->items);
	arr->items = NULL;
	arr->count = 0;
}

static Profile read_profile(toml_table_t *profiles, const char *name) {
	Profile p = {0};
	if (!profiles) return p;

	toml_table_t *tbl = toml_table_table(profiles, name);
	if (!tbl) return p;

	p.flags = read_string_field(tbl, "flags", NULL);
	p.defines = read_string_array(tbl, "defines");
	return p;
}

static void free_profile(Profile *p) {
	if (!p) return;
	free(p->flags);
	free_string_array(&p->defines);
}

bool parse_config(const char *filepath, config *cfg) {
	if (!filepath || !cfg) return false;
	memset(cfg, 0, sizeof(config));

	FILE *fp = fopen(filepath, "r");
	if (!fp) {
		perror("Error open file!");
		return false;
	}

	char errbuf[256];
	toml_table_t *root = toml_parse_file(fp, errbuf, sizeof(errbuf));
	fclose(fp);

	if (!root) {
		fprintf(stderr, "Parse error!: (%s): %s\n", filepath, errbuf);
		return false;
	}

	toml_table_t *project = toml_table_table(root, "project");
	if (!project) {
		fprintf(stderr, "Not found Project section!\n");
		toml_free(root);
		return false;
	}

	cfg->name = read_string_field(project, "name", "app");
	cfg->compiler = read_string_field(project, "compiler", "gcc");
	cfg->flags = read_string_field(project, "flags", "");
	cfg->sources = read_string_array(project, "sources");
	cfg->includes = read_string_array(project, "includes");
	cfg->standard = read_string_field(project, "standard", "gnu17");
	char *type = read_string_field(project, "type", "bin");
	

	if (!strcmp("bin", type)){
		cfg->type=TYPE_BIN;
	}
	else if (!strcmp("shared", type)){
		cfg->type=TYPE_SHARED;
	}
	else if (!strcmp("static", type)){
		cfg->type=TYPE_STATIC;
	}


	toml_table_t *profiles = toml_table_table(root, "profile");
	cfg->debug = read_profile(profiles, "debug");
	cfg->release = read_profile(profiles, "release");

	toml_table_t *deps = toml_table_table(root, "dependencies");
	cfg->lib_dirs = read_string_array(deps, "lib_dirs");
	cfg->libs = read_string_array(deps, "libs");
	cfg->web_headers = read_string_array(deps, "web_headers");
	cfg->git_libs = read_string_array(deps, "git_dependencies");

	toml_free(root);
	return true;
}

void free_config(config *cfg) {
	if (!cfg) return;

	free(cfg->name);
	free(cfg->compiler);
	free(cfg->flags);

	free_string_array(&cfg->sources);
	free_string_array(&cfg->includes);

	free_profile(&cfg->debug);
	free_profile(&cfg->release);

	free_string_array(&cfg->lib_dirs);
	free_string_array(&cfg->libs);
	free_string_array(&cfg->web_headers);

	memset(cfg, 0, sizeof(config));
}

bool parse_workspace(workspace *workspacecfg){
	FILE *fp = fopen("workspace", "r");
	if (!fp) {
		perror("Error open file!");
		return false;
	}

	char errbuf[256];
	toml_table_t *root = toml_parse_file(fp, errbuf, sizeof(errbuf));
	fclose(fp);

	toml_table_t *workspace = toml_table_table(root, "workspace");
	workspacecfg->projects = read_string_array(workspace, "projects");

	toml_free(root);
	return true;
}

void free_workspace(workspace *workspacecfg){
	free_string_array(&workspacecfg->projects);
}