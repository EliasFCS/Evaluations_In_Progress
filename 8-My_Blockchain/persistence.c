#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include "blockchain.h"

typedef struct s_reader
{
	int		fd;
	char	buf[4096];
	int		pos;
	int		len;
}	t_reader;

static int	count_node_blocks(t_node *node)
{
	int		count;
	t_block	*blk;

	count = 0;
	blk = node->blocks;
	while (blk)
	{
		count++;
		blk = blk->next;
	}
	return (count);
}

static int	save_node(int fd, t_node *node)
{
	t_block	*blk;
	int		blk_count;

	blk_count = count_node_blocks(node);
	if (!put_nbr_fd(fd, node->nid) || !put_str_fd(fd, " ")
		|| !put_nbr_fd(fd, blk_count) || !put_str_fd(fd, "\n"))
		return (0);
	blk = node->blocks;
	while (blk)
	{
		if (!put_nbr_fd(fd, str_len(blk->bid)) || !put_str_fd(fd, ":")
			|| !put_str_fd(fd, blk->bid) || !put_str_fd(fd, "\n"))
			return (0);
		blk = blk->next;
	}
	return (1);
}

int	save_backup(t_blockchain *bc)
{
	int		fd;
	t_node	*node;

	fd = open(BACKUP_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return (0);
	if (!put_str_fd(fd, "BCHN\n") || !put_nbr_fd(fd, bc->node_count)
		|| !put_str_fd(fd, "\n"))
	{
		close(fd);
		return (0);
	}
	node = bc->nodes;
	while (node)
	{
		if (!save_node(fd, node))
		{
			close(fd);
			return (0);
		}
		node = node->next;
	}
	close(fd);
	return (1);
}

static int	read_byte(t_reader *r, char *out)
{
	ssize_t	n;

	if (r->pos >= r->len)
	{
		n = read(r->fd, r->buf, sizeof(r->buf));
		if (n <= 0)
			return (0);
		r->pos = 0;
		r->len = (int)n;
	}
	*out = r->buf[r->pos++];
	return (1);
}

static int	read_exact(t_reader *r, char *dst, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (!read_byte(r, &dst[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	read_token_until(t_reader *r, char *dst, int max_len, char delim)
{
	int		len;
	char	ch;

	len = 0;
	while (read_byte(r, &ch))
	{
		if (ch == '\r' && delim == '\n')
			continue ;
		if (ch == delim)
		{
			dst[len] = '\0';
			return (1);
		}
		if (len >= max_len - 1)
			return (0);
		dst[len++] = ch;
	}
	return (0);
}

static int	load_node_blocks(t_reader *r, t_node *node, int blk_count)
{
	char	len_buf[32];
	char	*bid;
	int		bid_len;
	char	eol;
	int		j;

	j = 0;
	while (j < blk_count)
	{
		if (!read_token_until(r, len_buf, sizeof(len_buf), ':')
			|| !parse_int(len_buf, &bid_len) || bid_len <= 0)
			return (0);
		bid = (char *)malloc((size_t)bid_len + 1);
		if (!bid || !read_exact(r, bid, bid_len))
		{
			free(bid);
			return (0);
		}
		bid[bid_len] = '\0';
		if (!read_byte(r, &eol) || (eol == '\r' && !read_byte(r, &eol))
			|| eol != '\n' || add_block_to_node(node, bid) != 0)
		{
			free(bid);
			return (0);
		}
		free(bid);
		j++;
	}
	return (1);
}

static int	fail_load(t_blockchain *bc, int fd)
{
	free_blockchain(bc);
	close(fd);
	return (0);
}

int	load_backup(t_blockchain *bc)
{
	t_reader	r;
	char		buf[32];
	int			node_count;
	int			nid;
	int			blk_count;
	int			i;
	t_node		*node;

	r.fd = open(BACKUP_FILE, O_RDONLY);
	if (r.fd < 0)
		return (0);
	r.pos = 0;
	r.len = 0;
	if (!read_token_until(&r, buf, sizeof(buf), '\n') || !str_eq(buf, "BCHN"))
		return (fail_load(bc, r.fd));
	if (!read_token_until(&r, buf, sizeof(buf), '\n')
		|| !parse_int(buf, &node_count) || node_count < 0)
		return (fail_load(bc, r.fd));
	i = 0;
	while (i < node_count)
	{
		if (!read_token_until(&r, buf, sizeof(buf), ' ')
			|| !parse_int(buf, &nid))
			return (fail_load(bc, r.fd));
		if (!read_token_until(&r, buf, sizeof(buf), '\n')
			|| !parse_int(buf, &blk_count) || blk_count < 0)
			return (fail_load(bc, r.fd));
		if (add_node(bc, nid) != 0)
			return (fail_load(bc, r.fd));
		node = find_node(bc, nid);
		if (!load_node_blocks(&r, node, blk_count))
			return (fail_load(bc, r.fd));
		i++;
	}
	if (read_byte(&r, buf))
		return (fail_load(bc, r.fd));
	close(r.fd);
	return (1);
}
