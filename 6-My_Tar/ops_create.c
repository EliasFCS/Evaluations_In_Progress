#define _POSIX_C_SOURCE 200809L

#include "my_tar.h"
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>

#if defined(_WIN32) && !defined(lstat)
# define lstat(path, st) stat((path), (st))
#endif

static int	write_file_entry(int out_fd, const char *path, const struct stat *st)
{
	t_tar_header	hdr;
	unsigned char	buf[BLOCK_SIZE];
	int				in_fd;
	ssize_t			n;

	if (build_header(&hdr, path, st) != 0)
		return (1);
	if (write_full(out_fd, &hdr, BLOCK_SIZE) != 0)
		return (1);
	if (!S_ISREG(st->st_mode) || st->st_size == 0)
		return (0);
	in_fd = open(path, O_RDONLY);
	if (in_fd < 0)
	{
		put_err2("my_tar: Cannot open ", path);
		put_err("\n");
		return (1);
	}
	while ((n = read_full(in_fd, buf, BLOCK_SIZE)) > 0)
	{
		if ((size_t)n < BLOCK_SIZE)
			tar_memset(buf + n, 0, BLOCK_SIZE - (size_t)n);
		if (write_full(out_fd, buf, BLOCK_SIZE) != 0)
		{
			close(in_fd);
			return (1);
		}
	}
	close(in_fd);
	return (n < 0 ? 1 : 0);
}

static int	archive_path(int out_fd, const char *path)
{
	struct stat		st;
	DIR				*dir;
	struct dirent	*ent;
	char			child[256];
	int				err;

	if (lstat(path, &st) != 0)
	{
		put_err3("my_tar: ", path, ": Cannot stat: No such file or directory\n");
		return (1);
	}
	err = write_file_entry(out_fd, path, &st);
	if (err != 0)
		return (err);
	if (S_ISDIR(st.st_mode))
	{
		dir = opendir(path);
		if (!dir)
			return (0);
		while ((ent = readdir(dir)) != NULL)
		{
			if (tar_strcmp(ent->d_name, ".") == 0
				|| tar_strcmp(ent->d_name, "..") == 0)
				continue ;
			if (tar_strlen(path) + 1 + tar_strlen(ent->d_name) >= sizeof(child))
				continue ;
			tar_strcpy(child, path);
			if (child[tar_strlen(child) - 1] != '/')
				tar_strcat(child, "/");
			tar_strcat(child, ent->d_name);
			if (archive_path(out_fd, child) != 0)
				err = 1;
		}
		closedir(dir);
	}
	return (err);
}

int	run_create(const t_opts *opts)
{
	int	out_fd;
	int	i;
	int	err;

	out_fd = open_archive_write(opts->file, 1);
	if (out_fd < 0)
		return (1);
	err = 0;
	i = opts->arg_start;
	while (i < opts->argc)
	{
		if (archive_path(out_fd, opts->argv[i]) != 0)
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
	int			r_fd;
	int			w_fd;
	off_t		eoa;
	int			i;
	int			err;
	struct stat	st;
	time_t		old_mtime;
	int			exists;

	r_fd = open_archive_read(opts->file);
	if (r_fd < 0)
		return (1);
	eoa = find_eoa_offset(r_fd);
	if (eoa < 0)
	{
		put_err2("my_tar: Cannot open ", opts->file);
		put_err("\n");
		close(r_fd);
		return (1);
	}
	err = 0;
	w_fd = open(opts->file, O_WRONLY);
	if (w_fd < 0)
	{
		put_err2("my_tar: Cannot open ", opts->file);
		put_err("\n");
		close(r_fd);
		return (1);
	}
	if (lseek(w_fd, eoa, SEEK_SET) < 0)
	{
		close(w_fd);
		close(r_fd);
		return (1);
	}
	i = opts->arg_start;
	while (i < opts->argc)
	{
		const char	*target;

		target = opts->argv[i];
		if (lstat(target, &st) != 0)
		{
			put_err3("my_tar: ", target, ": Cannot stat: No such file or directory\n");
			err = 1;
			i++;
			continue ;
		}
		if (only_if_newer)
		{
			old_mtime = 0;
			exists = find_entry_mtime(r_fd, target, &old_mtime);
			if (exists == 1 && st.st_mtime <= old_mtime)
			{
				i++;
				continue ;
			}
		}
		if (write_file_entry(w_fd, target, &st) != 0)
			err = 1;
		i++;
	}
	if (write_zero_blocks(w_fd, 2) != 0)
		err = 1;
	close(w_fd);
	close(r_fd);
	return (err);
}