#define _POSIX_C_SOURCE 200809L

#include "my_tar.h"
#include <unistd.h>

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

size_t	tar_strlen(const char *s)
{
	size_t	n;

	n = 0;
	while (s && s[n] != '\0')
		n++;
	return (n);
}

int	tar_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] != '\0' && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int	tar_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && s1[i] != '\0' && s1[i] == s2[i])
		i++;
	if (i == n)
		return (0);
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

void	*tar_memcpy(void *dst, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;
	size_t				i;

	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dst);
}

void	*tar_memset(void *b, int c, size_t len)
{
	unsigned char	*p;
	size_t			i;

	p = (unsigned char *)b;
	i = 0;
	while (i < len)
	{
		p[i] = (unsigned char)c;
		i++;
	}
	return (b);
}

char	*tar_strcpy(char *dst, const char *src)
{
	size_t	i;

	i = 0;
	while (src[i] != '\0')
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (dst);
}

char	*tar_strcat(char *dst, const char *src)
{
	size_t	end;

	end = tar_strlen(dst);
	tar_strcpy(dst + end, src);
	return (dst);
}

void	put_err(const char *msg)
{
	write(STDERR_FILENO, msg, tar_strlen(msg));
}

void	put_err2(const char *a, const char *b)
{
	put_err(a);
	put_err(b);
}

void	put_err3(const char *a, const char *b, const char *c)
{
	put_err(a);
	put_err(b);
	put_err(c);
}

void	put_out(const char *s)
{
	write(STDOUT_FILENO, s, tar_strlen(s));
}

unsigned long	parse_octal(const char *buf, size_t len)
{
	unsigned long	val;
	size_t			i;

	val = 0;
	i = 0;
	while (i < len && (buf[i] == ' ' || buf[i] == '\0'))
		i++;
	while (i < len && buf[i] >= '0' && buf[i] <= '7')
	{
		val = (val << 3) + (unsigned long)(buf[i] - '0');
		i++;
	}
	return (val);
}

void	write_octal(char *buf, size_t len, unsigned long val)
{
	size_t	i;

	if (len == 0)
		return ;
	tar_memset(buf, '0', len - 1);
	buf[len - 1] = '\0';
	i = len - 1;
	while (i > 0)
	{
		i--;
		buf[i] = (char)('0' + (val & 7UL));
		val >>= 3;
		if (val == 0)
			break ;
	}
}

unsigned int	compute_checksum(const t_tar_header *hdr)
{
	const unsigned char	*p;
	unsigned int		sum;
	size_t				i;

	p = (const unsigned char *)hdr;
	sum = 0;
	i = 0;
	while (i < BLOCK_SIZE)
	{
		if (i >= 148 && i < 156)
			sum += (unsigned char)' ';
		else
			sum += p[i];
		i++;
	}
	return (sum);
}

int	verify_checksum(const t_tar_header *hdr)
{
	unsigned long	stored;

	stored = parse_octal(hdr->chksum, sizeof(hdr->chksum));
	return (stored == (unsigned long)compute_checksum(hdr));
}

int	is_zero_block(const unsigned char *buf)
{
	size_t	i;

	i = 0;
	while (i < BLOCK_SIZE)
	{
		if (buf[i] != 0)
			return (0);
		i++;
	}
	return (1);
}

static void	format_octal_field(char *dst, size_t cap, unsigned long val)
{
	size_t	pos;

	tar_memset(dst, '0', cap);
	if (cap >= 2)
		dst[cap - 2] = '\0';
	dst[cap - 1] = ' ';
	pos = cap - 2;
	while (pos > 0)
	{
		pos--;
		dst[pos] = (char)('0' + (val & 7UL));
		val >>= 3;
		if (val == 0)
			break ;
	}
}

int	build_header(t_tar_header *hdr, const char *path, const struct stat *st)
{
	size_t	path_len;

	tar_memset(hdr, 0, sizeof(*hdr));
	path_len = tar_strlen(path);
	if (path_len >= sizeof(hdr->name))
	{
		put_err2("my_tar: ", path);
		put_err(": File name too long\n");
		return (1);
	}
	tar_strcpy(hdr->name, path);
	write_octal(hdr->mode, sizeof(hdr->mode), (unsigned long)(st->st_mode & 07777));
	write_octal(hdr->uid, sizeof(hdr->uid), (unsigned long)st->st_uid);
	write_octal(hdr->gid, sizeof(hdr->gid), (unsigned long)st->st_gid);

	if (S_ISREG(st->st_mode))
	{
		hdr->typeflag = '0';
		write_octal(hdr->size, sizeof(hdr->size), (unsigned long)st->st_size);
	}
	else if (S_ISDIR(st->st_mode))
	{
		hdr->typeflag = '5';
		if (path_len + 1 < sizeof(hdr->name) && hdr->name[path_len - 1] != '/')
			tar_strcat(hdr->name, "/");
		write_octal(hdr->size, sizeof(hdr->size), 0UL);
	}
	else if (S_ISLNK(st->st_mode))
	{
#if !defined(_WIN32)
		ssize_t	len;

		hdr->typeflag = '2';
		len = readlink(path, hdr->linkname, sizeof(hdr->linkname) - 1);
		if (len < 0)
		{
			put_err2("my_tar: ", path);
			put_err(": Cannot readlink\n");
			return (1);
		}
		hdr->linkname[len] = '\0';
		write_octal(hdr->size, sizeof(hdr->size), 0UL);
#else
		hdr->typeflag = '0';
		write_octal(hdr->size, sizeof(hdr->size), 0UL);
#endif
	}
	else
	{
		hdr->typeflag = '0';
		write_octal(hdr->size, sizeof(hdr->size), 0UL);
	}

	write_octal(hdr->mtime, sizeof(hdr->mtime),
		(unsigned long)(st->st_mtime > 0 ? st->st_mtime : 0));
	tar_memcpy(hdr->magic, "ustar", 5);
	hdr->magic[5] = '\0';
	hdr->version[0] = '0';
	hdr->version[1] = '0';

#ifdef HAS_PWD_H
	{
		struct passwd	*pw;

		pw = getpwuid(st->st_uid);
		if (pw && pw->pw_name)
			tar_strcpy(hdr->uname, pw->pw_name);
	}
#endif
#ifdef HAS_GRP_H
	{
		struct group	*gr;

		gr = getgrgid(st->st_gid);
		if (gr && gr->gr_name)
			tar_strcpy(hdr->gname, gr->gr_name);
	}
#endif
#ifdef HAS_SYSMACROS_H
	write_octal(hdr->devmajor, sizeof(hdr->devmajor),
		(unsigned long)major(st->st_rdev));
	write_octal(hdr->devminor, sizeof(hdr->devminor),
		(unsigned long)minor(st->st_rdev));
#else
	write_octal(hdr->devmajor, sizeof(hdr->devmajor), 0UL);
	write_octal(hdr->devminor, sizeof(hdr->devminor), 0UL);
#endif
	format_octal_field(hdr->chksum, sizeof(hdr->chksum), compute_checksum(hdr));
	return (0);
}