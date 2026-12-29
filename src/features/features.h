#ifndef FEATURES_H
#define FEATURES_H

int build();
int init_project(const char *name);
int run(int argc, char **argv);
int test();
int install(int);
int generate_clangd();

#endif
