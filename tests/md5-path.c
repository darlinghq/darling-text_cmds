// Installer and maintenance scripts run /sbin/md5 by its path.
#include <stdio.h>
#include <string.h>

int main(void) {
	char line[128] = "";
	FILE* output = popen("/sbin/md5 -q -s abc", "r");
	if (output == NULL || fgets(line, sizeof(line), output) == NULL || pclose(output) != 0) {
		puts("FAIL: /sbin/md5 did not run");
		return 1;
	}
	if (strcmp(line, "900150983cd24fb0d6963f7d28e17f72\n") != 0) {
		printf("FAIL: unexpected digest %s", line);
		return 1;
	}
	puts("PASS");
	return 0;
}
