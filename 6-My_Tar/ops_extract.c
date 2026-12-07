#define _POSIX_C_SOURCE 200809L

#include "my_tar.h"
#include <fcntl.h>
#include <unistd.h>
#include <utime.h>

#if defined(_WIN32)
# include <io.h>
# define TAR_MKDIR(path, mode) mkdir(path)
#else
# define TAR_MKDIR(path, mode) mkdir((path), (mode))
#endif

static int	skip_data_blocks(int fd, unsigned long fsize)
{
	unsigned long	blocks;
	unsigned char	buf[BLOCK_SIZE];
	unsigned long	i;

	blocks = (fsize + BLOCK_SIZE - 1) / BLOCK_SIZE;
	if (lseek(fd, (off_t)(blocks * BLOCK_SIZE), SEEK_CUR) >= 0)
		return (0);
	i = 0;
	while (i < blocks)
	{
		if (read_full(fd, buf, BLOCK_SIZE) < BLOCK_SIZE)
			return (1);
		i++;
	}
	return (0);
}

int	run_list(const t_opts *opts)
{
	int				fd;
	unsigned char	block[BLOCK_SIZE];
	ssize_t			n;
	t_tar_header	*hdr;
	unsigned long	fsize;

	fd = open_archive_read(opts->file);
	if (fd < 0)
		return (1);
	while (1)
	{
		n = read_full(fd, block, BLOCK_SIZE);
		if (n < 0)
		{
			if (fd != STDIN_FILENO)
				close(fd);
			return (1);
		}
		if (n < BLOCK_SIZE || is_zero_block(block))
			break ;
		hdr = (t_tar_header *)block;
		if (!verify_checksum(hdr))
		{
			put_err("my_tar: Invalid header checksum\n");
			if (fd != STDIN_FILENO)
				close(fd);
			return (1);
		}
		put_out(hdr->name);
		put_out("\n");
		fsize = parse_octal(hdr->size, sizeof(hdr->size));
		if (skip_data_blocks(fd, fsize) != 0)
		{
			if (fd != STDIN_FILENO)
				close(fd);
			return (1);
		}
	}
	if (fd != STDIN_FILENO)
		close(fd);
	return (0);
}

static int	extract_single_entry(int fd, const t_tar_header *hdr)
{
	unsigned long	fsize;
	unsigned long	remaining;
	unsigned char	buf[BLOCK_SIZE];
	mode_t			mode;
	time_t			mtime;
	struct utimbuf	ut;
	int				out_fd;

	fsize = parse_octal(hdr->size, sizeof(hdr->size));
	mode = (mode_t)parse_octal(hdr->mode, sizeof(hdr->mode));
	mtime = (time_t)parse_octal(hdr->mtime, sizeof(hdr->mtime));

	if (hdr->typeflag == '5')
	{
		TAR_MKDIR(hdr->name, mode ? mode : 0755);
		chmod(hdr->name, mode ? mode : 0755);
		ut.actime = mtime;
		ut.modtime = mtime;
		utime(hdr->name, &ut);
		return (0);
	}
	if (hdr->typeflag == '2')
	{
#if defined(_WIN32)
		(void)hdr;
		return (0);
#else
		unlink(hdr->name);
		if (symlink(hdr->linkname, hdr->name) != 0)
			return (1);
		return (0);
#endif
	}

	unlink(hdr->name);
	out_fd = open(hdr->name, O_WRONLY | O_CREAT | O_TRUNC, mode ? mode : 0644);
	if (out_fd < 0)
	{
		put_err2("my_tar: Cannot create ", hdr->name);
		put_err("\n");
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
	chmod(hdr->name, mode ? mode : 0644);
	ut.actime = mtime;
	ut.modtime = mtime;
	utime(hdr->name, &ut);
	return (0);
}

int	run_extract(const t_opts *opts)
{
	int				fd;
	unsigned char	block[BLOCK_SIZE];
	ssize_t			n;
	t_tar_header	*hdr;
	int				err;

	fd = open_archive_read(opts->file);
	if (fd < 0)
		return (1);
	err = 0;
	while (1)
	{
		n = read_full(fd, block, BLOCK_SIZE);
		if (n < 0)
		{
			err = 1;
			break ;
		}
		if (n < BLOCK_SIZE || is_zero_block(block))
			break ;
		hdr = (t_tar_header *)block;
		if (!verify_checksum(hdr))
		{
			put_err("my_tar: Invalid header checksum\n");
			err = 1;
			break ;
		}
		if (extract_single_entry(fd, hdr) != 0)
			err = 1;
	}
	if (fd != STDIN_FILENO)
		close(fd);
	return (err);
}