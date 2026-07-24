#define _GNU_SOURCE
#include <errno.h>
#include <grp.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/types.h>
#include <unistd.h>

static void fail(const char *operation)
{
    perror(operation);
    _exit(126);
}

int main(int argc, char **argv)
{
    char *end = NULL;
    unsigned long id;
    struct rlimit core = { 0, 0 };
    uid_t uid;
    gid_t gid;

    if (argc < 4) {
        fprintf(stderr, "usage: isolate ROOT UID PROGRAM [ARG...]\n");
        return 64;
    }
    errno = 0;
    id = strtoul(argv[2], &end, 10);
    if (errno || !end || *end || id == 0 || id > 60000) {
        fprintf(stderr, "isolate: invalid uid\n");
        return 64;
    }
    uid = (uid_t)id;
    gid = (gid_t)id;

    if (chroot(argv[1]) < 0)
        fail("chroot");
    if (chdir("/") < 0)
        fail("chdir");
    if (setgroups(0, NULL) < 0)
        fail("setgroups");
    if (setresgid(gid, gid, gid) < 0)
        fail("setresgid");
    if (setresuid(uid, uid, uid) < 0)
        fail("setresuid");
    if (setrlimit(RLIMIT_CORE, &core) < 0)
        fail("setrlimit");
    if (prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) < 0)
        fail("no_new_privs");

    execv(argv[3], &argv[3]);
    fail("exec");
    return 126;
}

