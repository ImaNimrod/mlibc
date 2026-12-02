#include <bits/ensure.h>

#include <piggy/mntent.h>

#include <errno.h>
#include <limits.h>
#include <string.h>

namespace {
    char* internal_buf;
    size_t internal_bufsize;
} // namespace

#define SENTINEL (char *)&internal_buf

int addmntent(FILE* f, const struct mntent* mnt) {
    if (fseek(f, 0, SEEK_END)) {
        return 1;
    }

    return fprintf(f, "%s\t%s\t%s\n", mnt->mnt_fsname, mnt->mnt_dir, mnt->mnt_type) < 0;
}

int endmntent(FILE *f) {
    if (f) {
        fclose(f);
    }

    return 1;
}

struct mntent *getmntent(FILE* f) {
    static struct mntent mnt;
    return getmntent_r(f, &mnt, SENTINEL, 0);
}

/* Adapted from musl */
struct mntent* getmntent_r(FILE* f, struct mntent* mnt, char* linebuf, int buflen) {
    bool use_internal = (linebuf == SENTINEL);

    size_t i;
    int len;
    int n[8];

    do {
        if (use_internal) {
            getline(&internal_buf, &internal_bufsize, f);
            linebuf = internal_buf;
        } else {
            fgets(linebuf, buflen, f);
        }

        if (feof(f) || ferror(f)) {
            return nullptr;
        }

        if (!strchr(linebuf, '\n')) {
            fscanf(f, "%*[^\n]%*[\n]");
            errno = ERANGE;
            return nullptr;
        }

		len = strlen(linebuf);
		if(len > INT_MAX) {
			continue;
		}

        for(i = 0; i < sizeof n / sizeof *n; i++) {
            n[i] = len;
        }

        sscanf(linebuf, " %n%*s%n %n%*s%n %n%*s%n", n, n + 1, n + 2, n + 3, n + 4, n + 5);
    } while(linebuf[n[0]] == '#' || n[1] == len);

	linebuf[n[1]] = 0;
	linebuf[n[3]] = 0;
	linebuf[n[5]] = 0;
	linebuf[n[7]] = 0;

    mnt->mnt_fsname = linebuf + n[0];
    mnt->mnt_dir = linebuf + n[2];
    mnt->mnt_type = linebuf + n[4];

	return mnt;
}

FILE* setmntent(const char* name, const char* mode) {
    return fopen(name, mode);
}
