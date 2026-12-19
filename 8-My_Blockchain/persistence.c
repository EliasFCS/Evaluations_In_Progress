#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include "blockchain.h"

static int	write_all(int fd, const void *buf, int len)
{
	const char	*p;
	int			sent;
	ssize_t		n;

	p = (const char *)buf;
	sent = 0;
	while (sent < len)
	{
		n = write(fd, p + sent, (size_t)(len - sent));
		if (n <= 0)
			return (0);
		sent += (int)n;
	}
	return (1);
}

static int	read_all(int fd, void *buf, int len)
{
	char	*p;
	int		recvd;
	ssize_t	n;

	p = (char *)buf;
	recvd = 0;
	while (recvd < len)
	{
		n = read(fd, p + recvd, (size_t)(len - recvd));
		if (n <= 0)
			return (0);
		recvd += (int)n;
	}
	return (1);
}

int	save_backup(t_blockchain *bc)
{
	int		fd;
	int		magic;
	t_node	*node;
	t_block	*blk;
	int		blk_count;
	int		bid_len;

	fd = open(BACKUP_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return (0);
	magic = BACKUP_MAGIC;
	if (!write_all(fd, &magic, sizeof(int))
		|| !write_all(fd, &bc->node_count, sizeof(int)))
	{
		close(fd);
		return (0);
	}
	node = bc->nodes;
	while (node)
	{
		blk_count = 0;
		blk = node->blocks;
		while (blk)
		{
			blk_count++;
			blk = blk->next;
		}
		if (!write_all(fd, &node->nid, sizeof(int))
			|| !write_all(fd, &blk_count, sizeof(int)))
		{
			close(fd);
			return (0);
		}
		blk = node->blocks;
		while (blk)
		{
			bid_len = str_len(blk->bid);
			if (!write_all(fd, &bid_len, sizeof(int))
				|| !write_all(fd, blk->bid, bid_len))
			{
				close(fd);
				return (0);
			}
			blk = blk->next;
		}
		node = node->next;
	}
	close(fd);
	return (1);
}

int	load_backup(t_blockchain *bc)
{
	int		fd;
	int		magic;
	int		node_count;
	int		i;
	int		nid;
	int		blk_count;
	int		j;
	int		bid_len;
	char	*bid;
	t_node	*node;

	fd = open(BACKUP_FILE, O_RDONLY);
	if (fd < 0)
		return (0);
	if (!read_all(fd, &magic, sizeof(int)) || magic != BACKUP_MAGIC
		|| !read_all(fd, &node_count, sizeof(int)) || node_count < 0)
	{
		close(fd);
		return (0);
	}
	i = 0;
	while (i < node_count)
	{
		if (!read_all(fd, &nid, sizeof(int))
			|| !read_all(fd, &blk_count, sizeof(int)) || blk_count < 0)
		{
			free_blockchain(bc);
			close(fd);
			return (0);
		}
		if (add_node(bc, nid) != 0)
		{
			free_blockchain(bc);
			close(fd);
			return (0);
		}
		node = find_node(bc, nid);
		j = 0;
		while (j < blk_count)
		{
			if (!read_all(fd, &bid_len, sizeof(int)) || bid_len < 0)
			{
				free_blockchain(bc);
				close(fd);
				return (0);
			}
			bid = (char *)malloc((size_t)bid_len + 1);
			if (!bid || !read_all(fd, bid, bid_len))
			{
				free(bid);
				free_blockchain(bc);
				close(fd);
				return (0);
			}
			bid[bid_len] = '\0';
			if (add_block_to_node(node, bid) != 0)
			{
				free(bid);
				free_blockchain(bc);
				close(fd);
				return (0);
			}
			free(bid);
			j++;
		}
		i++;
	}
	close(fd);
	return (1);
}