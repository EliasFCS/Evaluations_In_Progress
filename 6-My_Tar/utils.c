#include "my_tar.h"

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

void	tar_strncpy(char *dst, const char *src, size_t max_chars)
{
	size_t	i;

	i = 0;
	while (i < max_chars && src[i] != '\0')
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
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

static size_t	trimmed_len(const char *s)
{
	size_t	len;

	len = tar_strlen(s);
	while (len > 1 && s[len - 1] == '/')
		len--;
	return (len);
}

int	names_match_norm(const char *a, const char *b)
{
	size_t	la;
	size_t	lb;

	la = trimmed_len(a);
	lb = trimmed_len(b);
	return (la == lb && tar_strncmp(a, b, la) == 0);
}

int	entry_matches_arg(const char *entry_name, const char *arg)
{
	size_t	le;
	size_t	la;

	le = trimmed_len(entry_name);
	la = trimmed_len(arg);
	if (la == 0)
		return (0);
	if (le == la && tar_strncmp(entry_name, arg, la) == 0)
		return (1);
	if (la == 1 && arg[0] == '/' && entry_name[0] == '/')
		return (1);
	if (le > la && entry_name[la] == '/' && tar_strncmp(entry_name, arg, la) == 0)
		return (1);
	return (0);
}

void	extract_header_name(const t_tar_header *hdr, char *out, size_t out_cap)
{
	size_t	plen;
	size_t	nlen;
	size_t	pos;

	if (out_cap == 0)
		return ;
	plen = 0;
	while (plen < sizeof(hdr->prefix) && hdr->prefix[plen] != '\0')
		plen++;
	nlen = 0;
	while (nlen < sizeof(hdr->name) && hdr->name[nlen] != '\0')
		nlen++;
	pos = 0;
	if (plen > 0)
	{
		size_t	copy_p;

		copy_p = plen < out_cap - 1 ? plen : out_cap - 1;
		tar_memcpy(out, hdr->prefix, copy_p);
		pos = copy_p;
		if (pos < out_cap - 1 && hdr->prefix[plen - 1] != '/')
			out[pos++] = '/';
	}
	if (nlen > 0 && pos < out_cap - 1)
	{
		size_t	copy_n;

		copy_n = nlen < (out_cap - 1 - pos) ? nlen : (out_cap - 1 - pos);
		tar_memcpy(out + pos, hdr->name, copy_n);
		pos += copy_n;
	}
	out[pos] = '\0';
}

static int	set_header_path(t_tar_header *hdr, const char *path, int is_dir)
{
	size_t	path_len;
	char	full[258];
	size_t	full_len;
	size_t	split;

	path_len = tar_strlen(path);
	if (path_len == 0 || path_len > 255)
		return (1);
	tar_strcpy(full, path);
	full_len = path_len;
	if (is_dir && full[full_len - 1] != '/')
	{
		if (full_len + 1 > 255)
			return (1);
		full[full_len++] = '/';
		full[full_len] = '\0';
	}
	if (full_len < sizeof(hdr->name))
	{
		tar_memcpy(hdr->name, full, full_len);
		return (0);
	}
	split = full_len - 1;
	while (split > 0)
	{
		if (full[split] == '/' && split <= sizeof(hdr->prefix)
			&& (full_len - split - 1) > 0
			&& (full_len - split - 1) < sizeof(hdr->name))
		{
			tar_memcpy(hdr->prefix, full, split);
			tar_memcpy(hdr->name, full + split + 1, full_len - split - 1);
			return (0);
		}
		split--;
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
	tar_memset(hdr, 0, sizeof(*hdr));
	if (set_header_path(hdr, path, S_ISDIR(st->st_mode)) != 0)
	{
		put_err2("my_tar: ", path);
		put_err(": File name too long\n");
		return (1);
	}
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
		write_octal(hdr->size, sizeof(hdr->size), 0UL);
	}
	else if (S_ISLNK(st->st_mode))
	{
#if !defined(_WIN32)
		char	linkbuf[101];
		ssize_t	len;

		hdr->typeflag = '2';
		len = readlink(path, linkbuf, sizeof(linkbuf));
		if (len < 0)
		{
			put_err2("my_tar: ", path);
			put_err(": Cannot readlink\n");
			return (1);
		}
		if (len >= (ssize_t)sizeof(hdr->linkname))
		{
			put_err2("my_tar: ", path);
			put_err(": Link name too long\n");
			return (1);
		}
		tar_memcpy(hdr->linkname, linkbuf, (size_t)len);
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
			tar_strncpy(hdr->uname, pw->pw_name, sizeof(hdr->uname) - 1);
	}
#endif
#ifdef HAS_GRP_H
	{
		struct group	*gr;

		gr = getgrgid(st->st_gid);
		if (gr && gr->gr_name)
			tar_strncpy(hdr->gname, gr->gr_name, sizeof(hdr->gname) - 1);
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
