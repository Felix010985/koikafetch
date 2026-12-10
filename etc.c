#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <pwd.h>
#include <sys/utsname.h>

void shell() {
    const char *sh = getenv("SHELL");
    printf("\033[26C\033[35mShell\033[0m: %s\n", sh ? sh : "unknown");
}

void kernel() {
    struct utsname uts;
    const char *rel = (uname(&uts) == 0) ? uts.release : "unknown";
    printf("\033[26C\033[35mKernel\033[0m: %s\n", rel);
}

const char *getuser() {
    struct passwd *pw = getpwuid(getuid());
    const char *user = pw ? pw->pw_name : "unknown";
    return user;
}

const char *gethost() {
    static char host[256] = "unknown";
    gethostname(host, sizeof(host));
    host[sizeof(host) - 1] = '\0';
    return host;
}

