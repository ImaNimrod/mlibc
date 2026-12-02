#ifndef _PIGGY_MNTENT_H
#define _PIGGY_MNTENT_H

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

struct mntent {
	char* mnt_fsname;
	char* mnt_dir;
	char* mnt_type;
};

#ifndef __MLIBC_ABI_ONLY

int addmntent(FILE* f, const struct mntent* mnt);
int endmntent(FILE* f);
struct mntent* getmntent(FILE* f);
struct mntent* getmntent_r(FILE* f, struct mntent* mnt, char* linebuf, int buflen);
FILE* setmntent(const char* filename, const char* type);

#endif /* !__MLIBC_ABI_ONLY */

#ifdef __cplusplus
}
#endif

#endif /* _MNTENT_H */
