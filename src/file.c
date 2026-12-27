//(C) Bogdan Yachmenev
//License GPLv3 Or Later

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

static void print_new_year(void){
	if (isatty(STDOUT_FILENO)) {
		printf("\033[1;32mHappy New Year!\033[0m\n");
	}
}

void check(void){
	if (getenv("BUILD_FORCE_NEW_YEAR") != NULL) {
		print_new_year();
		return;
	}

	time_t now = time(NULL);
	if (now == (time_t)-1) {
		return;
	}

	struct tm local_tm;
	if (localtime_r(&now, &local_tm) == NULL) {
		return;
	}

	if (local_tm.tm_mon == 0 &&
		local_tm.tm_mday == 1 &&
		local_tm.tm_hour == 0 &&
		local_tm.tm_min == 0) {
		print_new_year();
	}
}
