#include <stdlib.h>
#include "blockchain.h"

static void	free_node_blocks(t_node *node)
{
	t_block	*blk;
	t_block	*next_blk;

	blk = node->blocks;
	while (blk)
	{
		next_blk = blk->next;
		free(blk->bid);
		free(blk);
		blk = next_blk;
	}
	node->blocks = NULL;
}

t_node	*find_node(t_blockchain *bc, int nid)
{
	t_node	*cur;

	if (!bc)
		return (NULL);
	cur = bc->nodes;
	while (cur)
	{
		if (cur->nid == nid)
			return (cur);
		cur = cur->next;
	}
	return (NULL);
}

int	node_has_block(t_node *node, const char *bid)
{
	t_block	*cur;

	if (!node || !bid)
		return (0);
	cur = node->blocks;
	while (cur)
	{
		if (str_eq(cur->bid, bid))
			return (1);
		cur = cur->next;
	}
	return (0);
}

static int	count_blocks(t_node *node)
{
	int		count;
	t_block	*cur;

	count = 0;
	cur = node->blocks;
	while (cur)
	{
		count++;
		cur = cur->next;
	}
	return (count);
}

int	add_node(t_blockchain *bc, int nid)
{
	t_node	*node;
	t_node	*cur;

	if (find_node(bc, nid))
		return (ERR_NODE_EXISTS);
	node = (t_node *)malloc(sizeof(t_node));
	if (!node)
		return (ERR_RESOURCES);
	node->nid = nid;
	node->blocks = NULL;
	node->next = NULL;
	if (!bc->nodes)
		bc->nodes = node;
	else
	{
		cur = bc->nodes;
		while (cur->next)
			cur = cur->next;
		cur->next = node;
	}
	bc->node_count++;
	return (0);
}

int	rm_node(t_blockchain *bc, int nid)
{
	t_node	*cur;
	t_node	*prev;

	prev = NULL;
	cur = bc->nodes;
	while (cur)
	{
		if (cur->nid == nid)
		{
			if (prev)
				prev->next = cur->next;
			else
				bc->nodes = cur->next;
			free_node_blocks(cur);
			free(cur);
			bc->node_count--;
			return (0);
		}
		prev = cur;
		cur = cur->next;
	}
	return (ERR_NO_NODE);
}

int	rm_all_nodes(t_blockchain *bc)
{
	free_blockchain(bc);
	return (0);
}

int	add_block_to_node(t_node *node, const char *bid)
{
	t_block	*blk;
	t_block	*cur;

	if (!node)
		return (ERR_NO_NODE);
	if (node_has_block(node, bid))
		return (ERR_BLOCK_EXISTS);
	blk = (t_block *)malloc(sizeof(t_block));
	if (!blk)
		return (ERR_RESOURCES);
	blk->bid = str_dup(bid);
	if (!blk->bid)
	{
		free(blk);
		return (ERR_RESOURCES);
	}
	blk->next = NULL;
	if (!node->blocks)
		node->blocks = blk;
	else
	{
		cur = node->blocks;
		while (cur->next)
			cur = cur->next;
		cur->next = blk;
	}
	return (0);
}

int	rm_block_from_node(t_node *node, const char *bid)
{
	t_block	*cur;
	t_block	*prev;

	if (!node)
		return (ERR_NO_NODE);
	prev = NULL;
	cur = node->blocks;
	while (cur)
	{
		if (str_eq(cur->bid, bid))
		{
			if (prev)
				prev->next = cur->next;
			else
				node->blocks = cur->next;
			free(cur->bid);
			free(cur);
			return (0);
		}
		prev = cur;
		cur = cur->next;
	}
	return (ERR_NO_BLOCK);
}

int	is_synchronized(t_blockchain *bc)
{
	t_node	*first;
	t_node	*cur;
	t_block	*blk;
	int		first_count;

	if (!bc || bc->node_count <= 1)
		return (1);
	first = bc->nodes;
	first_count = count_blocks(first);
	cur = first->next;
	while (cur)
	{
		if (count_blocks(cur) != first_count)
			return (0);
		blk = first->blocks;
		while (blk)
		{
			if (!node_has_block(cur, blk->bid))
				return (0);
			blk = blk->next;
		}
		cur = cur->next;
	}
	return (1);
}

int	sync_blockchain(t_blockchain *bc)
{
	t_node	*src;
	t_node	*dst;
	t_block	*blk;
	int		err;

	if (!bc || bc->node_count <= 1)
		return (0);
	src = bc->nodes;
	while (src)
	{
		blk = src->blocks;
		while (blk)
		{
			dst = bc->nodes;
			while (dst)
			{
				if (!node_has_block(dst, blk->bid))
				{
					err = add_block_to_node(dst, blk->bid);
					if (err != 0)
						return (err);
				}
				dst = dst->next;
			}
			blk = blk->next;
		}
		src = src->next;
	}
	return (0);
}

void	free_blockchain(t_blockchain *bc)
{
	t_node	*node;
	t_node	*next_node;

	if (!bc)
		return ;
	node = bc->nodes;
	while (node)
	{
		next_node = node->next;
		free_node_blocks(node);
		free(node);
		node = next_node;
	}
	bc->nodes = NULL;
	bc->node_count = 0;
}
