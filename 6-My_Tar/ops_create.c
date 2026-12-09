#include "my_tar.h"

static int	write_file_entry(int out_fd, const char *path,
				const struct stat *st, off_t *bytes_written)
{
	t_tar_header	hdr;
	unsigned char	buf[BLOCK_SIZE];
	int				in_fd;
	ssize_t			n;
	unsigned long	remaining;

	if (build_header(&hdr, path, st) != 0)
		return (1);
	in_fd = -1;
	if (S_ISREG(st->st_mode) && st->st_size > 0)
	{
		in_fd = open(path, O_RDONLY | TAR_O_BINARY);
		if (in_fd < 0)
		{
			put_err2("my_tar: Cannot open ", path);
			put_err("\n");
			return (1);
		}
	}
	if (write_full(out_fd, &hdr, BLOCK_SIZE) != 0)
	{
		if (in_fd >= 0)
			close(in_fd);
		return (1);
	}
	*bytes_written += BLOCK_SIZE;
	if (in_fd < 0)
		return (0);
	remaining = (unsigned long)st->st_size;
	while (remaining > 0)
	{
		size_t	to_read;

		to_read = remaining < BLOCK_SIZE ? (size_t)remaining : BLOCK_SIZE;
		n = read_full(in_fd, buf, to_read);
		if (n < 0)
		{
			close(in_fd);
			return (1);
		}
		if ((size_t)n < BLOCK_SIZE)
			tar_memset(buf + n, 0, BLOCK_SIZE - (size_t)n);
		if (write_full(out_fd, buf, BLOCK_SIZE) != 0)
		{
			close(in_fd);
			return (1);
		}
		*bytes_written += BLOCK_SIZE;
		if ((size_t)n < to_read)
			remaining = 0;
		else
			remaining -= (unsigned long)to_read;
	}
	close(in_fd);
	return (0);
}

static int	archive_path(int out_fd, const char *path,
				int only_if_newer, off_t *cur_eoa)
{
	struct stat		st;
	DIR				*dir;
	struct dirent	*ent;
	int				err;
	int				should_write;

	if (lstat(path, &st) != 0)
	{
		put_err3("my_tar: ", path, ": Cannot stat: No such file or directory\n");
		return (1);
	}
	err = 0;
	should_write = 1;
	if (only_if_newer)
	{
		time_t	old_mtime;
		int		exists;

		old_mtime = 0;
		exists = find_entry_mtime(out_fd, path, *cur_eoa, &old_mtime);
		if (exists < 0)
			return (1);
		if (exists == 1 && st.st_mtime <= old_mtime)
			should_write = 0;
	}
	if (should_write)
	{
		off_t	written;

		if (cur_eoa != NULL && lseek(out_fd, *cur_eoa, SEEK_SET) < 0)
			return (1);
		written = 0;
		if (write_file_entry(out_fd, path, &st, &written) != 0)
			err = 1;
		if (cur_eoa != NULL)
			*cur_eoa += written;
	}
	if (S_ISDIR(st.st_mode))
	{
		size_t	plen;

		dir = opendir(path);
		if (!dir)
		{
			put_err2("my_tar: Cannot open ", path);
			put_err("\n");
			return (1);
		}
		plen = tar_strlen(path);
		while ((ent = readdir(dir)) != NULL)
		{
			char	*child;
			size_t	nlen;

			if (tar_strcmp(ent->d_name, ".") == 0
				|| tar_strcmp(ent->d_name, "..") == 0)
				continue ;
			nlen = tar_strlen(ent->d_name);
			child = (char *)malloc(plen + nlen + 2);
			if (!child)
			{
				closedir(dir);
				return (1);
			}
			tar_strcpy(child, path);
			if (plen > 0 && child[plen - 1] != '/')
				tar_strcat(child, "/");
			tar_strcat(child, ent->d_name);
			if (archive_path(out_fd, child, only_if_newer, cur_eoa) != 0)
				err = 1;
			free(child);
		}
		closedir(dir);
	}
	return (err);
}

int	run_create(const t_opts *opts)
{
	int		out_fd;
	int		i;
	int		err;
	off_t	dummy;

	out_fd = open_archive_write(opts->file, 1);
	if (out_fd < 0)
		return (1);
	err = 0;
	dummy = 0;
	(void)dummy;
	i = opts->arg_start;
	while (i < opts->argc)
	{
		if (archive_path(out_fd, opts->argv[i], 0, NULL) != 0)
			err = 1;
		i++;
	}
	if (write_zero_blocks(out_fd, 2) != 0)
		err = 1;
	if (out_fd != STDOUT_FILENO)
		close(out_fd);
	return (err);
}

int	run_append_or_update(const t_opts *opts, int only_if_newer)
{
	int		rw_fd;
	off_t	eoa;
	int		i;
	int		err;

	rw_fd = open_archive_rdwr(opts->file);
	if (rw_fd < 0)
		return (1);
	eoa = find_eoa_offset(rw_fd);
	if (eoa < 0)
	{
		put_err2("my_tar: Cannot open ", opts->file);
		put_err("\n");
		close(rw_fd);
		return (1);
	}
	err = 0;
	i = opts->arg_start;
	while (i < opts->argc)
	{
		if (archive_path(rw_fd, opts->argv[i], only_if_newer, &eoa) != 0)
			err = 1;
		i++;
	}
	if (lseek(rw_fd, eoa, SEEK_SET) < 0 || write_zero_blocks(rw_fd, 2) != 0)
		err = 1;
	close(rw_fd);
	return (err);
}
