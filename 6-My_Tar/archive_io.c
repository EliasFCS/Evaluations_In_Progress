#include "my_tar.h"

int	open_archive_read(const char *path)
{
	int	fd;

	if (path == NULL || tar_strcmp(path, "-") == 0)
		return (STDIN_FILENO);
	fd = open(path, O_RDONLY | TAR_O_BINARY);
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
	flags = O_WRONLY | O_CREAT | TAR_O_BINARY;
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

int	open_archive_rdwr(const char *path)
{
	int	fd;

	if (path == NULL || tar_strcmp(path, "-") == 0)
	{
		put_err2("my_tar: Cannot open ", path ? path : "-");
		put_err("\n");
		return (-1);
	}
	fd = open(path, O_RDWR | TAR_O_BINARY);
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

int	skip_data_blocks(int fd, unsigned long fsize)
{
	unsigned long	blocks;
	unsigned char	buf[BLOCK_SIZE];
	unsigned long	i;

	blocks = fsize / BLOCK_SIZE + (fsize % BLOCK_SIZE != 0);
	if (blocks == 0)
		return (0);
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

off_t	find_eoa_offset(int fd)
{
	unsigned char	block[BLOCK_SIZE];
	ssize_t			n;
	off_t			pos;

	if (lseek(fd, 0, SEEK_SET) < 0)
		return (-1);
	pos = 0;
	while (1)
	{
		t_tar_header	*hdr;
		unsigned long	fsize;
		unsigned long	data_blocks;

		n = read_full(fd, block, BLOCK_SIZE);
		if (n < 0)
			return (-1);
		if (n == 0)
			return (pos);
		if (n < BLOCK_SIZE)
			return (-1);
		if (is_zero_block(block))
			return (pos);
		hdr = (t_tar_header *)block;
		if (!verify_checksum(hdr))
			return (-1);
		fsize = parse_octal(hdr->size, sizeof(hdr->size));
		data_blocks = fsize / BLOCK_SIZE + (fsize % BLOCK_SIZE != 0);
		pos += BLOCK_SIZE + (off_t)(data_blocks * BLOCK_SIZE);
		if (lseek(fd, pos, SEEK_SET) < 0)
			return (-1);
	}
}

int	find_entry_mtime(int fd, const char *name, off_t limit, time_t *out_mtime)
{
	unsigned char	block[BLOCK_SIZE];
	char			entry_name[258];
	ssize_t			n;
	off_t			pos;
	int				found;

	if (lseek(fd, 0, SEEK_SET) < 0)
		return (-1);
	found = 0;
	pos = 0;
	while (pos < limit)
	{
		t_tar_header	*hdr;
		unsigned long	fsize;
		unsigned long	data_blocks;

		n = read_full(fd, block, BLOCK_SIZE);
		if (n < 0)
			return (-1);
		if (n < BLOCK_SIZE || is_zero_block(block))
			break ;
		hdr = (t_tar_header *)block;
		if (!verify_checksum(hdr))
			return (-1);
		extract_header_name(hdr, entry_name, sizeof(entry_name));
		if (names_match_norm(entry_name, name))
		{
			*out_mtime = (time_t)parse_octal(hdr->mtime, sizeof(hdr->mtime));
			found = 1;
		}
		fsize = parse_octal(hdr->size, sizeof(hdr->size));
		data_blocks = fsize / BLOCK_SIZE + (fsize % BLOCK_SIZE != 0);
		pos += BLOCK_SIZE + (off_t)(data_blocks * BLOCK_SIZE);
		if (data_blocks > 0 && lseek(fd, pos, SEEK_SET) < 0)
			return (-1);
	}
	return (found);
}
