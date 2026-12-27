// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

//! @brief returns the username for a uid

#include "getpwuid.h"

#include <errno.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <pwd.h>
#include <string.h>
#include <unistd.h>

//! @brief GetPwUid returns the username for a uid
//!
//! GetPwUid
//!
//! @param[in] uid
//! @parblock
//! The user identifier to lookup.
//! @endparblock
//!
//! @retval username as UTF-8 string, or NULL if unsuccessful
//!
char* GetPwUid(uid_t uid)
{
    struct passwd pwd;
    struct passwd* result = NULL;

    long initial = sysconf(_SC_GETPW_R_SIZE_MAX);
    size_t buflen = initial < 1 ? 2048 : static_cast<size_t>(initial);

    for (;;)
    {
        char* buf = static_cast<char*>(calloc(buflen, sizeof(char)));
        if (buf == NULL)
        {
            errno = ENOMEM;
            return NULL;
        }

        int ret = getpwuid_r(uid, &pwd, buf, buflen, &result);
        if (ret == 0)
        {
            // result == NULL means no user found
            if (result == NULL)
                errno = 0;
            char* username = result != NULL ? strdup(pwd.pw_name) : NULL;
            free(buf);
            return username;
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
