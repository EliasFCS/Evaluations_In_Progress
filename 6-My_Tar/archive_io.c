#include "my_tar.h"
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int	open_archive_read(const char *path)
{
	int	fd;

	if (path == NULL || tar_strcmp(path, "-") == 0)
		return (STDIN_FILENO);
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		put_err2("my_tar: Cannot open ", path);
		put_err("\n");
		return (-1);
	}
	return (fd);
}

int	open_archive_write(const char *path, int truncate_flag)
{
	int	fd;
	int	flags;

	if (path == NULL || tar_strcmp(path, "-") == 0)
		return (STDOUT_FILENO);
	flags = O_WRONLY | O_CREAT;
	if (truncate_flag)
		flags |= O_TRUNC;
	fd = open(path, flags, 0644);
	if (fd < 0)
	{
		put_err2("my_tar: Cannot open ", path);
		put_err("\n");
		return (-1);
	}
	return (fd);
}

ssize_t	read_full(int fd, void *buf, size_t count)
{
	unsigned char	*p;
	size_t			total;
	ssize_t			n;

	p = (unsigned char *)buf;
	total = 0;
	while (total < count)
	{
		n = read(fd, p + total, count - total);
		if (n < 0)
		{
			if (errno == EINTR)
				continue ;
			return (-1);
		}
		if (n == 0)
			break ;
		total += (size_t)n;
	}
	return ((ssize_t)total);
}

int	write_full(int fd, const void *buf, size_t count)
{
	const unsigned char	*p;
	size_t				total;
	ssize_t				n;

	p = (const unsigned char *)buf;
	total = 0;
	while (total < count)
	{
		n = write(fd, p + total, count - total);
		if (n < 0)
		{
			if (errno == EINTR)
				continue ;
			return (-1);
		}
		total += (size_t)n;
	}
	return (0);
}

int	write_zero_blocks(int fd, int count)
{
	unsigned char	zero[BLOCK_SIZE];
	int				i;

	tar_memset(zero, 0, sizeof(zero));
	i = 0;
	while (i < count)
	{
		if (write_full(fd, zero, BLOCK_SIZE) != 0)
			return (-1);
		i++;
	}
	return (0);
}

off_t	find_eoa_offset(int fd)
{
	unsigned char	block[BLOCK_SIZE];
	ssize_t			n;
	off_t			pos;
	int				zero_run;

	if (lseek(fd, 0, SEEK_SET) < 0)
		return (-1);
	zero_run = 0;
	pos = 0;
	while (1)
	{
		n = read_full(fd, block, BLOCK_SIZE);
		if (n < 0)
			return (-1);
		if (n == 0)
			return (pos);
		if (n < BLOCK_SIZE)
			return (pos + n);
		if (is_zero_block(block))
		{
			if (zero_run == 0)
				return (pos);
		}
		else
		{
			t_tar_header	*hdr;
			unsigned long	fsize;
			unsigned long	data_blocks;

			hdr = (t_tar_header *)block;
			if (!verify_checksum(hdr))
				return (-1);
			fsize = parse_octal(hdr->size, sizeof(hdr->size));
			data_blocks = (fsize + BLOCK_SIZE - 1) / BLOCK_SIZE;
			pos += BLOCK_SIZE + (off_t)(data_blocks * BLOCK_SIZE);
			if (lseek(fd, pos, SEEK_SET) < 0)
				return (-1);
			zero_run = 0;
			continue ;
		}
		pos += BLOCK_SIZE;
	}
}

int	find_entry_mtime(int fd, const char *name, time_t *out_mtime)
{
	unsigned char	block[BLOCK_SIZE];
	ssize_t			n;
	int				found;
	t_tar_header	*hdr;
	unsigned long	fsize;
	unsigned long	data_blocks;

	if (lseek(fd, 0, SEEK_SET) < 0)
		return (-1);
	found = 0;
	while (1)
	{
		n = read_full(fd, block, BLOCK_SIZE);
		if (n < 0)
			return (-1);
		if (n < BLOCK_SIZE || is_zero_block(block))
			break ;
		hdr = (t_tar_header *)block;
		if (!verify_checksum(hdr))
			return (-1);
		if (tar_strcmp(hdr->name, name) == 0)
		{
			*out_mtime = (time_t)parse_octal(hdr->mtime, sizeof(hdr->mtime));
			found = 1;
		}
		fsize = parse_octal(hdr->size, sizeof(hdr->size));
		data_blocks = (fsize + BLOCK_SIZE - 1) / BLOCK_SIZE;
		if (data_blocks > 0 && lseek(fd, (off_t)(data_blocks * BLOCK_SIZE), SEEK_CUR) < 0)
			return (-1);
	}
	return (found);
}