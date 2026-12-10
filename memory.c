#include <stdio.h>
#include <string.h>

int printmemory() {
    FILE *file = fopen("/proc/meminfo", "r");
    if (file == NULL) {
        perror("Oopsie fail");
        return 1;
    }

    char line[256];
    long total_kb = 0;
    long avail_kb = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        if (strncmp(line, "MemTotal:", 9) == 0) {
            sscanf(line + 9, "%ld", &total_kb);
        } else if (strncmp(line, "MemAvailable:", 13) == 0) {
            sscanf(line + 13, "%ld", &avail_kb);
        }

        if (total_kb > 0 && avail_kb > 0) {
            break;
        }
    }
    fclose(file);

    long total_mb = total_kb / 1024;
    long free_mb = avail_kb / 1024;
    long used_mb = total_mb - free_mb;

    printf("\033[26C\033[35mMemory\033[0m: %ldMB / %ldMB (%ld free)\n\n", used_mb, total_mb, free_mb);

    return 0;
}
