#include "my_tar.h"

typedef struct s_dir_meta {
	char				*path;
	mode_t				mode;
	time_t				mtime;
	struct s_dir_meta	*next;
}	t_dir_meta;

static int	init_match_array(const t_opts *opts, int **matched_out, int *nargs_out)
{
	int	nargs;
	int	*arr;
	int	i;

	nargs = opts->argc - opts->arg_start;
	if (nargs <= 0)
	{
		*matched_out = NULL;
		*nargs_out = 0;
		return (0);
	}
	arr = (int *)malloc(sizeof(int) * (size_t)nargs);
	if (!arr)
		return (1);
	i = 0;
	while (i < nargs)
	{
		arr[i] = 0;
		i++;
	}
	*matched_out = arr;
	*nargs_out = nargs;
	return (0);
}

static int	check_entry_args(const char *name, const t_opts *opts,
				int *matched, int nargs)
{
	int	hit;
	int	i;

	if (nargs == 0)
		return (1);
	hit = 0;
	i = 0;
	while (i < nargs)
	{
		if (entry_matches_arg(name, opts->argv[opts->arg_start + i]))
		{
			matched[i] = 1;
			hit = 1;
		}
		i++;
	}
	return (hit);
}

static int	report_unmatched(const t_opts *opts, const int *matched, int nargs)
{
	int	i;
	int	err;

	err = 0;
	i = 0;
	while (i < nargs)
	{
		if (!matched[i])
		{
			put_err3("my_tar: ", opts->argv[opts->arg_start + i],
				": Not found in archive\n");
			err = 1;
		}
		i++;
	}
	return (err);
}

int	run_list(const t_opts *opts)
{
	int				fd;
	unsigned char	block[BLOCK_SIZE];
	char			name[258];
	ssize_t			n;
	t_tar_header	*hdr;
	unsigned long	fsize;
	int				*matched;
	int				nargs;
	int				err;

	if (init_match_array(opts, &matched, &nargs) != 0)
		return (1);
	fd = open_archive_read(opts->file);
	if (fd < 0)
	{
		free(matched);
		return (1);
	}
	err = 0;
	while (1)
	{
		n = read_full(fd, block, BLOCK_SIZE);
		if (n < 0)
		{
			err = 1;
			break ;
		}
		if (n == 0)
			break ;
		if (n < BLOCK_SIZE)
		{
			put_err("my_tar: Truncated archive\n");
			err = 1;
			break ;
		}
		if (is_zero_block(block))
			break ;
		hdr = (t_tar_header *)block;
		if (!verify_checksum(hdr))
		{
			put_err("my_tar: Invalid header checksum\n");
			err = 1;
			break ;
		}
		extract_header_name(hdr, name, sizeof(name));
		if (check_entry_args(name, opts, matched, nargs))
		{
			put_out(name);
			put_out("\n");
		}
		fsize = parse_octal(hdr->size, sizeof(hdr->size));
		if (skip_data_blocks(fd, fsize) != 0)
		{
			put_err("my_tar: Truncated archive\n");
			err = 1;
			break ;
		}
	}
	if (err == 0 && report_unmatched(opts, matched, nargs) != 0)
		err = 1;
	free(matched);
	if (fd != STDIN_FILENO)
		close(fd);
	return (err);
}

static void	strip_trailing_slashes(const char *src, char *dst, size_t cap)
{
	size_t	len;

	tar_strncpy(dst, src, cap - 1);
	len = tar_strlen(dst);
	while (len > 1 && dst[len - 1] == '/')
	{
		dst[len - 1] = '\0';
		len--;
	}
}

static void	push_dir_meta(t_dir_meta **head, const char *path,
				mode_t mode, time_t mtime)
{
	t_dir_meta	*node;
	size_t		len;

	node = (t_dir_meta *)malloc(sizeof(t_dir_meta));
	if (!node)
		return ;
	len = tar_strlen(path);
	node->path = (char *)malloc(len + 1);
	if (!node->path)
	{
		free(node);
		return ;
	}
	tar_strcpy(node->path, path);
	node->mode = mode;
	node->mtime = mtime;
	node->next = *head;
	*head = node;
}

static void	apply_and_free_dir_metas(t_dir_meta *head)
{
	t_dir_meta		*next;
	struct utimbuf	ut;

	while (head != NULL)
	{
		next = head->next;
		chmod(head->path, head->mode);
		ut.actime = head->mtime;
		ut.modtime = head->mtime;
		utime(head->path, &ut);
		free(head->path);
		free(head);
		head = next;
	}
}

static int	extract_single_entry(int fd, const t_tar_header *hdr,
				const char *name, t_dir_meta **dirs)
{
	char			clean[258];
	unsigned long	fsize;
	unsigned long	remaining;
	unsigned char	buf[BLOCK_SIZE];
	mode_t			mode;
	time_t			mtime;
	struct utimbuf	ut;
	int				out_fd;

	strip_trailing_slashes(name, clean, sizeof(clean));
	fsize = parse_octal(hdr->size, sizeof(hdr->size));
	mode = (mode_t)(parse_octal(hdr->mode, sizeof(hdr->mode)) & 07777);
	mtime = (time_t)parse_octal(hdr->mtime, sizeof(hdr->mtime));
	if (hdr->typeflag == '5')
	{
		if (TAR_MKDIR(clean, 0755) != 0)
		{
			struct stat	st;

			if (errno != EEXIST || stat(clean, &st) != 0 || !S_ISDIR(st.st_mode))
			{
				put_err2("my_tar: Cannot mkdir ", clean);
				put_err("\n");
				return (1);
			}
		}
		push_dir_meta(dirs, clean, mode ? mode : 0755, mtime);
		return (0);
	}
	if (hdr->typeflag == '2')
	{
#if defined(_WIN32)
		return (0);
#else
		char	linkname[101];
		size_t	llen;

		llen = 0;
		while (llen < sizeof(hdr->linkname) && hdr->linkname[llen] != '\0')
			llen++;
		tar_memcpy(linkname, hdr->linkname, llen);
		linkname[llen] = '\0';
		unlink(clean);
		if (symlink(linkname, clean) != 0)
		{
			put_err2("my_tar: Cannot create symlink ", clean);
			put_err("\n");
			return (1);
		}
		return (0);
#endif
	}
	chmod(clean, 0644);
	unlink(clean);
	out_fd = open(clean, O_WRONLY | O_CREAT | O_TRUNC | TAR_O_BINARY,
			mode ? mode : 0644);
	if (out_fd < 0)
	{
		put_err2("my_tar: Cannot create ", clean);
		put_err("\n");
		skip_data_blocks(fd, fsize);
		return (1);
	}
	remaining = fsize;
	while (remaining > 0)
	{
		ssize_t	n;
		size_t	to_write;

		n = read_full(fd, buf, BLOCK_SIZE);
		if (n < BLOCK_SIZE)
		{
			close(out_fd);
			return (1);
		}
		to_write = remaining < BLOCK_SIZE ? (size_t)remaining : BLOCK_SIZE;
		if (write_full(out_fd, buf, to_write) != 0)
		{
			close(out_fd);
			return (1);
		}
		remaining -= (unsigned long)to_write;
	}
	close(out_fd);
	chmod(clean, mode ? mode : 0644);
	ut.actime = mtime;
	ut.modtime = mtime;
	utime(clean, &ut);
	return (0);
}

int	run_extract(const t_opts *opts)
{
	int				fd;
	unsigned char	block[BLOCK_SIZE];
	char			name[258];
	ssize_t			n;
	t_tar_header	*hdr;
	int				*matched;
	int				nargs;
	t_dir_meta		*dirs;
	int				err;
	int				fatal;

	if (init_match_array(opts, &matched, &nargs) != 0)
		return (1);
	fd = open_archive_read(opts->file);
	if (fd < 0)
	{
		free(matched);
		return (1);
	}
	dirs = NULL;
	err = 0;
	fatal = 0;
	while (1)
	{
		n = read_full(fd, block, BLOCK_SIZE);
		if (n < 0)
		{
			err = 1;
			fatal = 1;
			break ;
		}
		if (n == 0)
			break ;
		if (n < BLOCK_SIZE)
		{
			put_err("my_tar: Truncated archive\n");
			err = 1;
			fatal = 1;
			break ;
		}
		if (is_zero_block(block))
			break ;
		hdr = (t_tar_header *)block;
		if (!verify_checksum(hdr))
		{
			put_err("my_tar: Invalid header checksum\n");
			err = 1;
			fatal = 1;
			break ;
		}
		extract_header_name(hdr, name, sizeof(name));
		if (check_entry_args(name, opts, matched, nargs))
		{
			if (extract_single_entry(fd, hdr, name, &dirs) != 0)
				err = 1;
		}
		else
		{
			unsigned long	fsize;

			fsize = parse_octal(hdr->size, sizeof(hdr->size));
			if (skip_data_blocks(fd, fsize) != 0)
			{
				put_err("my_tar: Truncated archive\n");
				err = 1;
				fatal = 1;
				break ;
			}
		}
	}
	apply_and_free_dir_metas(dirs);
	if (!fatal && report_unmatched(opts, matched, nargs) != 0)
		err = 1;
	free(matched);
	if (fd != STDIN_FILENO)
		close(fd);
	return (err);
}
