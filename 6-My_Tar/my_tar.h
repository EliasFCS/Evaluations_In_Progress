#ifndef MY_TAR_H
#define MY_TAR_H

#define _POSIX_C_SOURCE 200809L

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <pwd.h>
#include <grp.h>
#include <utime.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define BLOCK_SIZE 512
#define NAME_MAX_LEN 100
#define PREFIX_MAX_LEN 155

enum tar_mode {
    MODE_NONE = 0,
    MODE_CREATE,
    MODE_APPEND,
    MODE_LIST,
    MODE_UPDATE,
    MODE_EXTRACT
};

#endif