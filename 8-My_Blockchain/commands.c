#include <stdlib.h>
#include "blockchain.h"

static int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\r');
}

static int	count_tokens(const char *line)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (line[i])
	{
		while (is_space(line[i]))
			i++;
		if (!line[i])
			break ;
		count++;
		while (line[i] && !is_space(line[i]))
			i++;
	}
	return (count);
}

static char	**tokenize(char *line, int *argc)
{
	char	**argv;
	int		total;
	int		idx;
	int		i;

	total = count_tokens(line);
	*argc = total;
	if (total == 0)
		return (NULL);
	argv = (char **)malloc(sizeof(char *) * (size_t)total);
	if (!argv)
		return (NULL);
	idx = 0;
	i = 0;
	while (line[i] && idx < total)
	{
		while (is_space(line[i]))
			i++;
		if (!line[i])
			break ;
		argv[idx++] = &line[i];
		while (line[i] && !is_space(line[i]))
			i++;
		if (line[i])
			line[i++] = '\0';
	}
	return (argv);
}

static int	has_dup_nid(int *nids, int count, int target)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (nids[i] == target)
			return (1);
		i++;
	}
	return (0);
}

static int	parse_nid_list(int argc, char **argv, int start, int **out)
{
	int	count;
	int	*nids;
	int	i;

	count = argc - start;
	nids = (int *)malloc(sizeof(int) * (size_t)count);
	if (!nids)
		return (ERR_RESOURCES);
	i = 0;
	while (i < count)
	{
		if (!parse_int(argv[start + i], &nids[i]))
		{
			free(nids);
			return (ERR_CMD_NOT_FOUND);
		}
		i++;
	}
	*out = nids;
	return (0);
}

static int	cmd_add_block_all(t_blockchain *bc, const char *bid)
{
	t_node	*cur;
	t_node	*undo;
	int		err;

	if (!bc->nodes)
		return (print_err(ERR_NO_NODE));
	cur = bc->nodes;
	while (cur)
	{
		if (node_has_block(cur, bid))
			return (print_err(ERR_BLOCK_EXISTS));
		cur = cur->next;
	}
	cur = bc->nodes;
	while (cur)
	{
		err = add_block_to_node(cur, bid);
		if (err != 0)
		{
			undo = bc->nodes;
			while (undo != cur)
			{
				rm_block_from_node(undo, bid);
				undo = undo->next;
			}
			return (print_err(err));
		}
		cur = cur->next;
	}
	put_str("OK\n");
	return (0);
}

static int	cmd_add_block_list(t_blockchain *bc, const char *bid,
	int argc, char **argv)
{
	int		*nids;
	int		count;
	int		i;
	int		err;
	t_node	*node;

	err = parse_nid_list(argc, argv, 3, &nids);
	if (err != 0)
		return (print_err(err));
	count = argc - 3;
	i = 0;
	while (i < count)
	{
		node = find_node(bc, nids[i]);
		if (!node)
			return (free(nids), print_err(ERR_NO_NODE));
		if (node_has_block(node, bid) || has_dup_nid(nids, i, nids[i]))
			return (free(nids), print_err(ERR_BLOCK_EXISTS));
		i++;
	}
	i = 0;
	while (i < count)
	{
		err = add_block_to_node(find_node(bc, nids[i]), bid);
		if (err != 0)
		{
			while (--i >= 0)
				rm_block_from_node(find_node(bc, nids[i]), bid);
			return (free(nids), print_err(err));
		}
		i++;
	}
	free(nids);
	put_str("OK\n");
	return (0);
}

static int	cmd_add(t_blockchain *bc, int argc, char **argv)
{
	int	nid;
	int	err;

	if (argc < 3)
		return (print_err(ERR_CMD_NOT_FOUND));
	if (str_eq(argv[1], "node"))
	{
		if (argc != 3 || !parse_int(argv[2], &nid))
			return (print_err(ERR_CMD_NOT_FOUND));
		err = add_node(bc, nid);
		if (err != 0)
			return (print_err(err));
		put_str("OK\n");
		return (0);
	}
	if (str_eq(argv[1], "block"))
	{
		if (argc < 4)
			return (print_err(ERR_CMD_NOT_FOUND));
		if (str_eq(argv[3], "*"))
		{
			if (argc != 4)
				return (print_err(ERR_CMD_NOT_FOUND));
			return (cmd_add_block_all(bc, argv[2]));
		}
		return (cmd_add_block_list(bc, argv[2], argc, argv));
	}
	return (print_err(ERR_CMD_NOT_FOUND));
}

static int	cmd_rm_node_list(t_blockchain *bc, int argc, char **argv)
{
	int	*nids;
	int	count;
	int	i;
	int	err;

	err = parse_nid_list(argc, argv, 2, &nids);
	if (err != 0)
		return (print_err(err));
	count = argc - 2;
	i = 0;
	while (i < count)
	{
		if (!find_node(bc, nids[i]) || has_dup_nid(nids, i, nids[i]))
			return (free(nids), print_err(ERR_NO_NODE));
		i++;
	}
	i = 0;
	while (i < count)
	{
		rm_node(bc, nids[i]);
		i++;
	}
	free(nids);
	put_str("OK\n");
	return (0);
}

static int	cmd_rm_block_all(t_blockchain *bc, const char *bid)
{
	t_node	*cur;
	int		found;

	if (!bc->nodes)
		return (print_err(ERR_NO_NODE));
	found = 0;
	cur = bc->nodes;
	while (cur)
	{
		if (node_has_block(cur, bid))
			found = 1;
		cur = cur->next;
	}
	if (!found)
		return (print_err(ERR_NO_BLOCK));
	cur = bc->nodes;
	while (cur)
	{
		rm_block_from_node(cur, bid);
		cur = cur->next;
	}
	put_str("OK\n");
	return (0);
}

static int	cmd_rm_block_list(t_blockchain *bc, const char *bid,
	int argc, char **argv)
{
	int		*nids;
	int		count;
	int		i;
	int		err;
	t_node	*node;

	err = parse_nid_list(argc, argv, 3, &nids);
	if (err != 0)
		return (print_err(err));
	count = argc - 3;
	i = 0;
	while (i < count)
	{
		node = find_node(bc, nids[i]);
		if (!node)
			return (free(nids), print_err(ERR_NO_NODE));
		if (!node_has_block(node, bid) || has_dup_nid(nids, i, nids[i]))
			return (free(nids), print_err(ERR_NO_BLOCK));
		i++;
	}
	i = 0;
	while (i < count)
	{
		rm_block_from_node(find_node(bc, nids[i]), bid);
		i++;
	}
	free(nids);
	put_str("OK\n");
	return (0);
}

static int	cmd_rm(t_blockchain *bc, int argc, char **argv)
{
	if (argc < 3)
		return (print_err(ERR_CMD_NOT_FOUND));
	if (str_eq(argv[1], "node"))
	{
		if (str_eq(argv[2], "*"))
		{
			if (argc != 3)
				return (print_err(ERR_CMD_NOT_FOUND));
			rm_all_nodes(bc);
			put_str("OK\n");
			return (0);
		}
		return (cmd_rm_node_list(bc, argc, argv));
	}
	if (str_eq(argv[1], "block"))
	{
		if (argc < 4)
			return (print_err(ERR_CMD_NOT_FOUND));
		if (str_eq(argv[3], "*"))
		{
			if (argc != 4)
				return (print_err(ERR_CMD_NOT_FOUND));
			return (cmd_rm_block_all(bc, argv[2]));
		}
		return (cmd_rm_block_list(bc, argv[2], argc, argv));
	}
	return (print_err(ERR_CMD_NOT_FOUND));
}

static void	cmd_ls(t_blockchain *bc, int long_fmt)
{
	t_node	*node;
	t_block	*blk;

	node = bc->nodes;
	while (node)
	{
		put_nbr(node->nid);
		if (long_fmt)
		{
			put_str(":");
			blk = node->blocks;
			while (blk)
			{
				put_str(" ");
				put_str(blk->bid);
				blk = blk->next;
			}
		}
		put_str("\n");
		node = node->next;
	}
}

static int	dispatch_command(t_blockchain *bc, int argc, char **argv,
	int *should_quit)
{
	int	err;

	if (str_eq(argv[0], "add"))
		return (cmd_add(bc, argc, argv));
	if (str_eq(argv[0], "rm"))
		return (cmd_rm(bc, argc, argv));
	if (str_eq(argv[0], "ls"))
	{
		if (argc == 1)
			return (cmd_ls(bc, 0), 0);
		if (argc == 2 && str_eq(argv[1], "-l"))
			return (cmd_ls(bc, 1), 0);
		return (print_err(ERR_CMD_NOT_FOUND));
	}
	if (str_eq(argv[0], "sync"))
	{
		if (argc != 1)
			return (print_err(ERR_CMD_NOT_FOUND));
		err = sync_blockchain(bc);
		if (err != 0)
			return (print_err(err));
		return (put_str("OK\n"), 0);
	}
	if (str_eq(argv[0], "quit"))
	{
		if (argc != 1)
			return (print_err(ERR_CMD_NOT_FOUND));
		put_str("Backing up blockchain...\n");
		save_backup(bc);
		*should_quit = 1;
		return (0);
	}
	return (print_err(ERR_CMD_NOT_FOUND));
}

int	execute_command(t_blockchain *bc, char *line, int *should_quit)
{
	char	**argv;
	int		argc;
	int		res;

	argv = tokenize(line, &argc);
	if (argc == 0)
		return (0);
	if (!argv)
		return (print_err(ERR_RESOURCES));
	res = dispatch_command(bc, argc, argv, should_quit);
	free(argv);
	return (res);
}
