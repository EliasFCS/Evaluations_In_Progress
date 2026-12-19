#include <stdio.h>
#include "blockchain.h"

#define MAX_ARGS 128

static int	tokenize(char *line, char **argv)
{
	int	argc;
	int	i;

	argc = 0;
	i = 0;
	while (line[i] && argc < MAX_ARGS)
	{
		while (line[i] == ' ' || line[i] == '\t')
			i++;
		if (!line[i])
			break ;
		argv[argc++] = &line[i];
		while (line[i] && line[i] != ' ' && line[i] != '\t')
			i++;
		if (line[i])
		{
			line[i] = '\0';
			i++;
		}
	}
	return (argc);
}

static int	cmd_add(t_blockchain *bc, int argc, char **argv)
{
	int		i;
	int		nid;
	int		err;
	t_node	*cur;

	if (argc < 3)
		return (print_err(ERR_CMD_NOT_FOUND));
	if (str_eq(argv[1], "node"))
	{
		if (argc != 3 || !parse_int(argv[2], &nid))
			return (print_err(ERR_CMD_NOT_FOUND));
		err = add_node(bc, nid);
		if (err != 0)
			return (print_err(err));
		printf("OK\n");
		return (0);
	}
	if (str_eq(argv[1], "block"))
	{
		if (argc < 4)
			return (print_err(ERR_CMD_NOT_FOUND));
		if (str_eq(argv[3], "*"))
		{
			if (!bc->nodes)
				return (print_err(ERR_NO_NODE));
			cur = bc->nodes;
			while (cur)
			{
				err = add_block_to_node(cur, argv[2]);
				if (err != 0)
					return (print_err(err));
				cur = cur->next;
			}
			printf("OK\n");
			return (0);
		}
		i = 3;
		while (i < argc)
		{
			if (!parse_int(argv[i], &nid))
				return (print_err(ERR_CMD_NOT_FOUND));
			if (!find_node(bc, nid))
				return (print_err(ERR_NO_NODE));
			i++;
		}
		i = 3;
		while (i < argc)
		{
			parse_int(argv[i], &nid);
			err = add_block_to_node(find_node(bc, nid), argv[2]);
			if (err != 0)
				return (print_err(err));
			i++;
		}
		printf("OK\n");
		return (0);
	}
	return (print_err(ERR_CMD_NOT_FOUND));
}

static int	cmd_rm(t_blockchain *bc, int argc, char **argv)
{
	int		i;
	int		nid;
	int		err;
	t_node	*cur;
	t_node	*next;

	if (argc < 3)
		return (print_err(ERR_CMD_NOT_FOUND));
	if (str_eq(argv[1], "node"))
	{
		if (argc == 3 && str_eq(argv[2], "*"))
		{
			rm_all_nodes(bc);
			printf("OK\n");
			return (0);
		}
		i = 2;
		while (i < argc)
		{
			if (!parse_int(argv[i], &nid))
				return (print_err(ERR_CMD_NOT_FOUND));
			if (!find_node(bc, nid))
				return (print_err(ERR_NO_NODE));
			i++;
		}
		i = 2;
		while (i < argc)
		{
			parse_int(argv[i], &nid);
			err = rm_node(bc, nid);
			if (err != 0)
				return (print_err(err));
			i++;
		}
		printf("OK\n");
		return (0);
	}
	if (str_eq(argv[1], "block"))
	{
		if (argc < 4)
			return (print_err(ERR_CMD_NOT_FOUND));
		if (str_eq(argv[3], "*"))
		{
			if (!bc->nodes)
				return (print_err(ERR_NO_NODE));
			cur = bc->nodes;
			while (cur)
			{
				next = cur->next;
				err = rm_block_from_node(cur, argv[2]);
				if (err != 0)
					return (print_err(err));
				cur = next;
			}
			printf("OK\n");
			return (0);
		}
		i = 3;
		while (i < argc)
		{
			if (!parse_int(argv[i], &nid))
				return (print_err(ERR_CMD_NOT_FOUND));
			if (!find_node(bc, nid))
				return (print_err(ERR_NO_NODE));
			if (!node_has_block(find_node(bc, nid), argv[2]))
				return (print_err(ERR_NO_BLOCK));
			i++;
		}
		i = 3;
		while (i < argc)
		{
			parse_int(argv[i], &nid);
			rm_block_from_node(find_node(bc, nid), argv[2]);
			i++;
		}
		printf("OK\n");
		return (0);
	}
	return (print_err(ERR_CMD_NOT_FOUND));
}

static void	cmd_ls(t_blockchain *bc, int argc, char **argv)
{
	int		long_fmt;
	t_node	*node;
	t_block	*blk;

	long_fmt = (argc == 2 && str_eq(argv[1], "-l"));
	node = bc->nodes;
	while (node)
	{
		if (!long_fmt)
		{
			printf("%d\n", node->nid);
		}
		else
		{
			printf("%d:", node->nid);
			blk = node->blocks;
			while (blk)
			{
				printf(" %s", blk->bid);
				blk = blk->next;
			}
			printf("\n");
		}
		node = node->next;
	}
}

int	execute_command(t_blockchain *bc, char *line, int *should_quit)
{
	char	*argv[MAX_ARGS];
	int		argc;
	int		err;

	argc = tokenize(line, argv);
	if (argc == 0)
		return (0);
	if (str_eq(argv[0], "add"))
		return (cmd_add(bc, argc, argv));
	if (str_eq(argv[0], "rm"))
		return (cmd_rm(bc, argc, argv));
	if (str_eq(argv[0], "ls"))
	{
		if (argc == 1 || (argc == 2 && str_eq(argv[1], "-l")))
		{
			cmd_ls(bc, argc, argv);
			return (0);
		}
		return (print_err(ERR_CMD_NOT_FOUND));
	}
	if (str_eq(argv[0], "sync"))
	{
		if (argc != 1)
			return (print_err(ERR_CMD_NOT_FOUND));
		err = sync_blockchain(bc);
		if (err != 0)
			return (print_err(err));
		printf("OK\n");
		return (0);
	}
	if (str_eq(argv[0], "quit"))
	{
		if (argc != 1)
			return (print_err(ERR_CMD_NOT_FOUND));
		printf("Backing up blockchain...\n");
		save_backup(bc);
		*should_quit = 1;
		return (0);
	}
	return (print_err(ERR_CMD_NOT_FOUND));
}