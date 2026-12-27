// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

//! @brief returns the groupname for a gid

#include "getgrgid.h"

#include <errno.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <grp.h>
#include <string.h>
#include <unistd.h>

//! @brief GetGrGid returns the groupname for a gid
//!
//! GetGrGid
//!
//! @param[in] gid
//! @parblock
//! The group identifier to lookup.
//! @endparblock
//!
//! @retval groupname as UTF-8 string, or NULL if unsuccessful
//!
char* GetGrGid(gid_t gid)
{
    struct group grp;
    struct group* result = NULL;

    long initial = sysconf(_SC_GETGR_R_SIZE_MAX);
    size_t buflen = initial < 1 ? 2048 : static_cast<size_t>(initial);

    for (;;)
    {
        char* buf = static_cast<char*>(calloc(buflen, sizeof(char)));
        if (buf == NULL)
        {
            errno = ENOMEM;
            return NULL;
        }

        int ret = getgrgid_r(gid, &grp, buf, buflen, &result);
        if (ret == 0)
        {
            // result == NULL means no group found
            if (result == NULL)
                errno = 0;
            char* groupname = result != NULL ? strdup(grp.gr_name) : NULL;
            free(buf);
            return groupname;
        }

        free(buf);
        if (ret != ERANGE || buflen > SIZE_MAX / 2)
        {
            errno = ret;
            return NULL;
        }
        buflen *= 2;
    }
}
