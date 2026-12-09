#ifndef MY_TAR_H
#define MY_TAR_H

#define _POSIX_C_SOURCE 200809L

#include <stddef.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <utime.h>
#include <errno.h>

#if defined(__has_include)
# if __has_include(<pwd.h>)
#  include <pwd.h>
#  define HAS_PWD_H 1
# endif
# if __has_include(<grp.h>)
#  include <grp.h>
#  define HAS_GRP_H 1
# endif
# if __has_include(<sys/sysmacros.h>)
#  include <sys/sysmacros.h>
#  define HAS_SYSMACROS_H 1
# endif
#endif

#ifndef S_ISLNK
# define S_ISLNK(mode) (0)
#endif

#if defined(_WIN32) && !defined(lstat)
# define lstat(path, st) stat((path), (st))
#endif

#if defined(_WIN32)
# include <io.h>
# define TAR_MKDIR(path, mode) mkdir(path)
#else
# define TAR_MKDIR(path, mode) mkdir((path), (mode))
#endif

#ifdef O_BINARY
# define TAR_O_BINARY O_BINARY
#else
# define TAR_O_BINARY 0
#endif

#define BLOCK_SIZE 512

typedef struct s_tar_header {
	char	name[100];
	char	mode[8];
	char	uid[8];
	char	gid[8];
	char	size[12];
	char	mtime[12];
	char	chksum[8];
	char	typeflag;
	char	linkname[100];
	char	magic[6];
	char	version[2];
	char	uname[32];
	char	gname[32];
	char	devmajor[8];
	char	devminor[8];
	char	prefix[155];
	char	pad[12];
}	t_tar_header;

typedef enum e_mode {
	MODE_NONE = 0,
	MODE_CREATE,
	MODE_APPEND,
	MODE_LIST,
	MODE_UPDATE,
	MODE_EXTRACT
}	t_mode;

typedef struct s_opts {
	t_mode		mode;
	const char	*file;
	int			argc;
	char		**argv;
	int			arg_start;
}	t_opts;

size_t			tar_strlen(const char *s);
int				tar_strcmp(const char *s1, const char *s2);
int				tar_strncmp(const char *s1, const char *s2, size_t n);
void			*tar_memcpy(void *dst, const void *src, size_t n);
void			*tar_memset(void *b, int c, size_t len);
char			*tar_strcpy(char *dst, const char *src);
char			*tar_strcat(char *dst, const char *src);
void			tar_strncpy(char *dst, const char *src, size_t max_chars);
void			put_err(const char *msg);
void			put_err2(const char *a, const char *b);
void			put_err3(const char *a, const char *b, const char *c);
void			put_out(const char *s);

unsigned long	parse_octal(const char *buf, size_t len);
void			write_octal(char *buf, size_t len, unsigned long val);
unsigned int	compute_checksum(const t_tar_header *hdr);
int				verify_checksum(const t_tar_header *hdr);
int				is_zero_block(const unsigned char *buf);
int				build_header(t_tar_header *hdr, const char *path,
					const struct stat *st);
void			extract_header_name(const t_tar_header *hdr, char *out,
					size_t out_cap);
int				names_match_norm(const char *a, const char *b);
int				entry_matches_arg(const char *entry_name, const char *arg);

int				open_archive_read(const char *path);
int				open_archive_write(const char *path, int truncate_flag);
int				open_archive_rdwr(const char *path);
ssize_t			read_full(int fd, void *buf, size_t count);
int				write_full(int fd, const void *buf, size_t count);
int				write_zero_blocks(int fd, int count);
int				skip_data_blocks(int fd, unsigned long fsize);
off_t			find_eoa_offset(int fd);
int				find_entry_mtime(int fd, const char *name, off_t limit,
					time_t *out_mtime);

int				run_create(const t_opts *opts);
int				run_append_or_update(const t_opts *opts, int only_if_newer);
int				run_list(const t_opts *opts);
int				run_extract(const t_opts *opts);

#endif
