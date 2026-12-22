// Copyright 2026, Dario Casalinuovo. All rights reserved.

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifndef AROS_ROOT
#define AROS_ROOT "/system/apps/AROS"
#endif

int
main(int argc, char** argv)
{
	const char* root = getenv("AROS_ROOT");
	if (root == NULL || *root == '\0')
		root = AROS_ROOT;

	char path[PATH_MAX];
	if (chdir(root) != 0) {
		fprintf(stderr, "AROS: cannot enter %s\n", root);
		return 1;
	}

	char libs[PATH_MAX];
	const char* old = getenv("LD_LIBRARY_PATH");
	snprintf(libs, sizeof(libs), "%s%s%s", root, old != NULL ? ":" : "",
		old != NULL ? old : "");
	setenv("LD_LIBRARY_PATH", libs, 1);

#ifdef WINDOW_MODE
	unsetenv("VOS_SINGLE_WINDOW");
	setenv("VOS_WINMAP", "1", 1);
#else
	unsetenv("VOS_WINMAP");
	setenv("VOS_SINGLE_WINDOW", "1", 1);
#endif

	snprintf(path, sizeof(path), "%s/boot/linux/AROSBootstrap", root);
	argv[0] = path;
	execv(path, argv);
	perror("AROS: exec");
	return 1;
}
