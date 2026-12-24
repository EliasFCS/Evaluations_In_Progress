<p align="center">
<img src="./Readme_assets/Banner.svg" alt="Banner" width="100%" height="auto" />
</p>

<br />

<div align="center">
  <a href="https://code.visualstudio.com/docs/cpp/config-mingw" target="_blank" rel="noopener">
    <img src="./Readme_assets/MakeFileBadge.svg" alt="Makefile Badge" width="180" height="35" />
  </a>
  &nbsp;&nbsp;
  <a href="https://koor.fr" target="_blank" rel="noopener">
    <img src="./Readme_assets/HeaderCBadge.svg" alt="Header C Badge" width="180" height="35" />
  </a>
  &nbsp;&nbsp;
  <a href="https://koor.fr" target="_blank" rel="noopener">
    <img src="./Readme_assets/CBadge.svg" alt="Language C Badge" width="180" height="35" />
  </a>
  &nbsp;&nbsp;
  <a href="https://learn.microsoft.com/fr-fr/windows/wsl/install" target="_blank" rel="noopener">
    <img src="./Readme_assets/WSLBadge.svg" alt="WSL Badge" width="180" height="35" />
  </a>
</div>


<br />
<br />
<br />
<br />
<br />
<br />

<div align="center">

# Blockchain

<br />

<img src="./Readme_assets/ReadmeRessource.svg" alt="Blockchain Icon" width="200" align="center">

<br/>

*"Picture of linked blocks"*

</div>

<br />
<br />

<div align="center">

## {🗂️}\ Summary

<br />

<h3>
  <a href="#context" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Context</kbd>
  </a>
</h3>


<br />

<h3>
  <a href="#guide" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Guide</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#more-information" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">More Information</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#download" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Download</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#future" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Future</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#credits" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Credits</kbd>
  </a>
</h3>

<br />
<br />

> Clickable Buttons !

</div>

<br />
<br />


<div align="center">

<h2 id="context">{📚}\ Context</h2>

</div>

<br />

> ---
>
> The objective of this project is to **create and manage an interactive blockchain simulation**, using the **C programming language** and a strictly limited set of system and library functions.
>
> The program, named **`my_blockchain`**, launches an interactive command prompt that restores a previously saved chain when a backup exists, or initializes a fresh blockchain when none is found.
>
> Through the prompt, the user can dynamically manage **nodes** (identified by integer NIDs) and **blocks** (identified by string BIDs), inspect the chain, synchronize all nodes so they share the exact same set of blocks, and persist the full state to disk upon exiting.
>
> At every prompt cycle, the CLI dynamically recomputes and displays the chain state:
>
> * **`[sN]> `**: Indicates that all **`N`** nodes in the blockchain are synchronized.
>
> * **`[-N]> `**: Indicates that the **`N`** nodes in the blockchain do not currently share identical block sets.
>
> The project must comply with strict technical constraints, allowing only **`malloc(3)`**, **`free(3)`**, **`printf(3)`**, **`write(2)`**, **`open(2)`**, **`read(2)`**, and **`close(2)`**, while prohibiting multiline macros, `.c` file inclusions, and macros containing logic.
>
> The main objective is to build a clean, modular, leak-free C architecture capable of managing linked data structures, atomic CLI commands, dynamic input reading, and reliable file persistence.
>
> ---

<br />

<div align="center">

<img src="./Readme_assets/ReadmeRessource1.jpg" alt="C Logo" width="200" align="center">

<br />

*"Language C Logo"*


<br />
<br />

<h2 id="guide">{📖}\ Guide</h2>

</div>

<br />

> <a href="https://docs.getbifrost.ai/deployment-guides/how-to/install-make" target="_blank" rel="noopener">
>  <img src="./Readme_assets/MakeFileBadge.svg" alt="Makefile Badge" width="250" height="50" />
> </a>
> <br>
> <br>
>
> First, I structured a **`Makefile`** to compile the modular C source files using **`gcc`** with strict compiler flags (**`-Wall -Wextra -Werror`**).
>
> Treating every warning as a compilation error guarantees clean type usage, zero unused declarations, and strict conformance across every translation unit.
>
> The Makefile compiles each `.c` file into its corresponding `.o` object file and links them into the final **`my_blockchain`** executable.
>
> <br>
>
> #### Compilation & Build:
>
> The project uses **`gcc`** with the following flags:
>
> * **`-Wall`**: Enables standard compiler warnings.
>
> * **`-Wextra`**: Enables additional warnings beyond `-Wall`.
>
> * **`-Werror`**: Treats all compiler warnings as errors.
>
> <br>
>
> #### Available Rules:
>
> * **`make`**: Compiles the project and generates the **`my_blockchain`** executable.
>
> <br>
>
> * **`make clean`**: Removes all generated object files (`.o`).
>
> <br>
>
> * **`make fclean`**: Removes object files and the generated executable.
>
> <br>
>
> * **`make re`**: Performs a clean rebuild from scratch.

```Makefile
NAME	= my_blockchain
CC	= gcc
CFLAGS	= -Wall -Wextra -Werror

SRCS	= main.c \
	  commands.c \
	  chain.c \
	  persistence.c \
	  utils.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c blockchain.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME) $(NAME).exe

re: fclean all

.PHONY: all clean fclean re
```

<br />
<br />
<br />
<br />

> <a href="https://koor.fr/C/Tutorial/Qualificateurs.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/HeaderCBadge.svg" alt="Header C Badge" width="150" height="50" />
> </a>
> <br>
> <br>
>
> Next, I centralized all shared constants, data structures, and function prototypes inside **`blockchain.h`**.
>
> The header defines the backup filename constant, the six standardized error codes (`ERR_RESOURCES` through `ERR_CMD_NOT_FOUND`), the linked-list structures representing blocks, nodes, and the overall blockchain, as well as the public module interfaces.
>
> #### Main Constants:
>
> * **`BACKUP_FILE`**: Target path (`"my_blockchain.bak"`) used to store and restore the serialized blockchain state.
> * **`ERR_RESOURCES` (`1`)** to **`ERR_CMD_NOT_FOUND` (`6`)**: Error identifiers mapped directly to the specification messages.
>
> #### Main Structures:
>
> **`t_block`**
>
> Represents a block stored inside a node.
>
> * **`bid`**: Dynamically allocated string identifier of the block.
> * **`next`**: Pointer to the next block in the node's list.
>
> **`t_node`**
>
> Represents a node in the blockchain.
>
> * **`nid`**: Integer identifier of the node.
> * **`blocks`**: Linked list of `t_block` entries belonging to the node.
> * **`next`**: Pointer to the next node in the blockchain.
>
> **`t_blockchain`**
>
> Represents the root state of the blockchain.
>
> * **`nodes`**: Head pointer to the linked list of nodes.
> * **`node_count`**: Total number of active nodes in the chain.

> [!NOTE]
> All macro definitions in **`blockchain.h`** are single-line constant definitions, strictly avoiding multiline macros and logic macros.

```c
#ifndef BLOCKCHAIN_H
# define BLOCKCHAIN_H

# define BACKUP_FILE "my_blockchain.bak"

# define ERR_RESOURCES 1
# define ERR_NODE_EXISTS 2
# define ERR_BLOCK_EXISTS 3
# define ERR_NO_NODE 4
# define ERR_NO_BLOCK 5
# define ERR_CMD_NOT_FOUND 6

typedef struct s_block
{
	char			*bid;
	struct s_block	*next;
}	t_block;

typedef struct s_node
{
	int				nid;
	t_block			*blocks;
	struct s_node	*next;
}	t_node;

typedef struct s_blockchain
{
	t_node	*nodes;
	int		node_count;
}	t_blockchain;

int		str_len(const char *s);
int		str_eq(const char *a, const char *b);
char	*str_dup(const char *s);
int		write_all_fd(int fd, const void *buf, int len);
int		put_str_fd(int fd, const char *s);
int		put_nbr_fd(int fd, int n);
void	put_str(const char *s);
void	put_nbr(int n);
int		parse_int(const char *s, int *out);
char	*read_line_stdin(int *eof);
int		print_err(int code);

t_node	*find_node(t_blockchain *bc, int nid);
int		node_has_block(t_node *node, const char *bid);
int		add_node(t_blockchain *bc, int nid);
int		rm_node(t_blockchain *bc, int nid);
int		rm_all_nodes(t_blockchain *bc);
int		add_block_to_node(t_node *node, const char *bid);
int		rm_block_from_node(t_node *node, const char *bid);
int		is_synchronized(t_blockchain *bc);
int		sync_blockchain(t_blockchain *bc);
void	free_blockchain(t_blockchain *bc);

int		load_backup(t_blockchain *bc);
int		save_backup(t_blockchain *bc);

int		execute_command(t_blockchain *bc, char *line, int *should_quit);

#endif
```

<br />
<br />
<br />
<br />

> ---
>
> Next, I split the implementation into five focused C source files, each responsible for a distinct layer of the application: **startup & REPL lifecycle**, **chain data management**, **command parsing & execution**, **backup persistence**, and **low-level string/I/O utilities**.
>
> ---

<br />
<br />


> <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/CBadge.svg" alt="C Badge" width="250" height="50" />
> </a>
>
> <br />
>
> ### main.c:
>
> This file implements the **program entry point** and the interactive **Read-Eval-Print Loop (REPL)**.
>
> At startup, **`main()`** initializes an empty `t_blockchain` structure and attempts to restore a saved state via **`load_backup()`**, displaying either `"Restoring From Backup"` or `"No Backup Found: Starting New Blockchain"`.
>
> Before every input line, **`print_prompt()`** recomputes the synchronization indicator (`s` or `-`) via **`is_synchronized()`** and writes `[sN]> ` or `[-N]> ` directly using unbuffered descriptor output so the prompt always appears immediately before blocking on **`read_line_stdin()`**.
>
> When **`Ctrl+D`** (end of input) is reached or **`quit`** sets `should_quit`, the loop exits cleanly and **`free_blockchain()`** releases all allocated nodes and blocks.

```c
#include <stdlib.h>
#include "blockchain.h"

static void	print_prompt(t_blockchain *bc)
{
	put_str("[");
	if (is_synchronized(bc))
		put_str("s");
	else
		put_str("-");
	put_nbr(bc->node_count);
	put_str("]> ");
}

int	main(void)
{
	t_blockchain	bc;
	char			*line;
	int				should_quit;
	int				eof;

	bc.nodes = NULL;
	bc.node_count = 0;
	if (load_backup(&bc))
		put_str("Restoring From Backup\n");
	else
		put_str("No Backup Found: Starting New Blockchain\n");
	should_quit = 0;
	while (!should_quit)
	{
		print_prompt(&bc);
		line = read_line_stdin(&eof);
		if (!line)
		{
			if (eof)
				put_str("\n");
			else
				print_err(ERR_RESOURCES);
			break ;
		}
		execute_command(&bc, line, &should_quit);
		free(line);
	}
	free_blockchain(&bc);
	return (0);
}
```

<br />
<br />
<br />
<br />

> <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/CBadge.svg" alt="C Badge" width="250" height="50" />
> </a>
>
> <br />
>
> ### chain.c:
>
> This file manages the **core blockchain data structures and synchronization logic**.
>
> Nodes and blocks are appended to the tail of their respective linked lists, preserving exact insertion order across `ls`, `ls -l`, and backup/restore cycles.
>
> Key responsibilities include:
>
> * **Node Management**: **`find_node()`**, **`add_node()`**, **`rm_node()`**, and **`rm_all_nodes()`**.
> * **Block Management**: **`node_has_block()`**, **`add_block_to_node()`**, and **`rm_block_from_node()`**.
> * **Synchronization**: **`is_synchronized()`** verifies whether every node contains the exact same set of block IDs, while **`sync_blockchain()`** propagates missing blocks across all nodes.
> * **Memory Cleanup**: **`free_node_blocks()`** and **`free_blockchain()`** release all heap memory cleanly.

```c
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
```

<br />
<br />
<br />
<br />

> <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/CBadge.svg" alt="C Badge" width="250" height="50" />
> </a>
>
> <br />
>
> ### commands.c:
>
> This file handles **command tokenization, validation, and atomic execution**.
>
> Rather than imposing a static argument limit, **`tokenize()`** counts tokens dynamically and allocates an exact `argv` array for any number of target nodes.
>
> Multi-node commands (`add block bid nid...`, `rm node nid...`, `rm block bid nid...`) validate all arguments, check target existence, and detect duplicate NIDs **before** modifying the blockchain, ensuring failed commands leave the chain untouched and OOM failures roll back cleanly.

```c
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
```

<br />
<br />
<br />
<br />

> <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/CBadge.svg" alt="C Badge" width="250" height="50" />
> </a>
>
> <br />
>
> ### persistence.c:
>
> This file implements **blockchain serialization and restoration** using low-level POSIX file operations (**`open()`**, **`read()`**, **`write()`**, **`close()`**).
>
> **`save_backup()`** writes a portable length-prefixed ASCII snapshot (`BCHN` header, node count, per-node NID & block count, and `<len>:<bid>` entries) to **`my_blockchain.bak`**.
>
> **`load_backup()`** reads through a 4096-byte buffered **`t_reader`** to minimize system calls, validates every record, preserves original node and block order, and cleans up safely via **`fail_load()`** if the backup is missing or malformed.

```c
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
```

<br />
<br />
<br />
<br />

> <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/CBadge.svg" alt="C Badge" width="250" height="50" />
> </a>
>
> <br />
>
> ### utils.c:
>
> This file provides **custom string helpers, unbuffered I/O routines, input reading, and error formatting** built strictly on top of the allowed system calls.
>
> * **String Helpers**: **`str_len()`**, **`str_eq()`**, and **`str_dup()`** eliminate any dependency on `<string.h>`.
> * **Descriptor Output**: **`write_all_fd()`**, **`put_str_fd()`**, **`put_nbr_fd()`**, **`put_str()`**, and **`put_nbr()`** guarantee complete unbuffered writes and clean handling of `INT_MIN`.
> * **Input & Validation**: **`parse_int()`** validates 32-bit signed integers with overflow protection, **`read_line_stdin()`** reads lines dynamically while handling CRLF and `Ctrl+D` (`EOF`), and **`print_err()`** outputs standardized `nok:` messages.

```c
#include <stdlib.h>
#include <unistd.h>
#include "blockchain.h"

int	str_len(const char *s)
{
	int	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

int	str_eq(const char *a, const char *b)
{
	int	i;

	if (!a || !b)
		return (0);
	i = 0;
	while (a[i] && b[i])
	{
		if (a[i] != b[i])
			return (0);
		i++;
	}
	return (a[i] == b[i]);
}

char	*str_dup(const char *s)
{
	int		len;
	int		i;
	char	*copy;

	if (!s)
		return (NULL);
	len = str_len(s);
	copy = (char *)malloc((size_t)len + 1);
	if (!copy)
		return (NULL);
	i = 0;
	while (i < len)
	{
		copy[i] = s[i];
		i++;
	}
	copy[len] = '\0';
	return (copy);
}

int	write_all_fd(int fd, const void *buf, int len)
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

int	put_str_fd(int fd, const char *s)
{
	if (!s)
		return (1);
	return (write_all_fd(fd, s, str_len(s)));
}

int	put_nbr_fd(int fd, int n)
{
	char			buf[16];
	unsigned int	val;
	int				i;

	i = 16;
	if (n < 0)
		val = (unsigned int)(-(n + 1)) + 1U;
	else
		val = (unsigned int)n;
	if (val == 0)
		buf[--i] = '0';
	while (val > 0)
	{
		buf[--i] = (char)('0' + (val % 10U));
		val /= 10U;
	}
	if (n < 0)
		buf[--i] = '-';
	return (write_all_fd(fd, &buf[i], 16 - i));
}

void	put_str(const char *s)
{
	put_str_fd(1, s);
}

void	put_nbr(int n)
{
	put_nbr_fd(1, n);
}

int	parse_int(const char *s, int *out)
{
	int					i;
	int					sign;
	unsigned long long	val;
	unsigned long long	limit;
	unsigned long long	digit;

	if (!s || !s[0] || !out)
		return (0);
	i = 0;
	sign = 1;
	if (s[i] == '-' || s[i] == '+')
	{
		if (s[i] == '-')
			sign = -1;
		i++;
	}
	if (!s[i])
		return (0);
	limit = (sign == 1) ? 2147483647ULL : 2147483648ULL;
	val = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		digit = (unsigned long long)(s[i] - '0');
		if (val > (limit - digit) / 10ULL)
			return (0);
		val = val * 10ULL + digit;
		i++;
	}
	if (sign == -1 && val == 2147483648ULL)
		*out = -2147483647 - 1;
	else
		*out = (int)val * sign;
	return (1);
}

static int	grow_buffer(char **buf, int *cap, int needed)
{
	int		new_cap;
	char	*new_buf;
	int		i;

	if (needed <= *cap)
		return (1);
	new_cap = (*cap == 0) ? 128 : *cap * 2;
	while (new_cap < needed)
		new_cap *= 2;
	new_buf = (char *)malloc((size_t)new_cap);
	if (!new_buf)
		return (0);
	i = 0;
	while (i < *cap && *buf)
	{
		new_buf[i] = (*buf)[i];
		i++;
	}
	free(*buf);
	*buf = new_buf;
	*cap = new_cap;
	return (1);
}

char	*read_line_stdin(int *eof)
{
	char	*buf;
	int		cap;
	int		len;
	char	ch;
	ssize_t	n;

	*eof = 0;
	buf = NULL;
	cap = 0;
	len = 0;
	while (1)
	{
		n = read(0, &ch, 1);
		if (n == 0)
		{
			if (len == 0)
				return (*eof = 1, free(buf), NULL);
			break ;
		}
		if (n < 0)
			return (free(buf), NULL);
		if (ch == '\n')
			break ;
		if (!grow_buffer(&buf, &cap, len + 2))
			return (free(buf), NULL);
		buf[len++] = ch;
	}
	if (!grow_buffer(&buf, &cap, len + 1))
		return (free(buf), NULL);
	if (len > 0 && buf[len - 1] == '\r')
		len--;
	buf[len] = '\0';
	return (buf);
}

int	print_err(int code)
{
	if (code == ERR_RESOURCES)
		put_str("nok: no more resources available on the computer\n");
	else if (code == ERR_NODE_EXISTS)
		put_str("nok: this node already exists\n");
	else if (code == ERR_BLOCK_EXISTS)
		put_str("nok: this block already exists\n");
	else if (code == ERR_NO_NODE)
		put_str("nok: node doesn't exist\n");
	else if (code == ERR_NO_BLOCK)
		put_str("nok: block doesn't exist\n");
	else
		put_str("nok: command not found\n");
	return (code);
}
```

<br />
<br />
<br />
<br />

<div align="center">

<h2 id="more-information">{🗞️}\ More Information</h2>

<em>Technical overview of the interactive commands, prompt state, error codes, and persistence model.</em>

<br />

</div>

> ---
>
> #### 1. Supported Commands:
>
> | Command | Description |
> |:---:|:---|
> | **`add node nid`** | Adds a node with integer identifier `nid` to the blockchain. |
> | **`rm node nid...`** | Removes nodes identified by `nid` (or `*` to remove all nodes and free memory). |
> | **`add block bid nid...`** | Adds string block `bid` to the specified `nid` nodes (or `*` for every node). |
> | **`rm block bid nid...`** | Removes block `bid` from the specified `nid` nodes (or `*` from all nodes holding it). |
> | **`ls`** | Lists all node identifiers in insertion order. |
> | **`ls -l`** | Lists each node identifier alongside its associated block identifiers (`nid: bid1 bid2`). |
> | **`sync`** | Synchronizes all nodes so every node holds the complete union of blocks. |
> | **`quit`** | Persists the blockchain state to `my_blockchain.bak` and exits cleanly. |
>
> <br />
> <br />
>
> #### 2. Prompt Format:
>
> The prompt is recomputed before every read cycle:
>
> * **`[`**: Opening bracket.
> * **`s` / `-`**: Synchronization flag (`s` when synchronized, `-` when out of sync).
> * **`n`**: Current number of nodes (`node_count`).
> * **`]> `**: Closing bracket, chevron, and trailing space.
>
> <br />
> <br />
>
> #### 3. Standardized Error Messages:
>
> | Code | Message |
> |:---:|:---|
> | **`1`** | `nok: no more resources available on the computer` |
> | **`2`** | `nok: this node already exists` |
> | **`3`** | `nok: this block already exists` |
> | **`4`** | `nok: node doesn't exist` |
> | **`5`** | `nok: block doesn't exist` |
> | **`6`** | `nok: command not found` |
>
> <br />
> <br />
>
> #### 4. Persistence & Backup Format:
>
> Upon **`quit`**, **`save_backup()`** writes a structured length-prefixed snapshot to **`my_blockchain.bak`**:
>
> * Header magic line **`BCHN`** followed by the total **`node_count`**.
> * Each node record stores `<nid> <blk_count>` followed by `<bid_len>:<bid>` lines.
> * On startup, **`load_backup()`** validates every field and restores both node/block order and synchronization status.
>
> <br />
> <br />
>
> #### 5. Memory Management & Input Safety:
>
> Dynamic memory allocation is handled exclusively with **`malloc()`** and **`free()`**.
>
> Multi-node commands perform full pre-validation before mutating state and roll back on allocation failure, while **`Ctrl+D`** (`EOF`) exits the prompt cleanly without leaking memory or looping indefinitely.
>
> ---

> [!NOTE]
> #### Interactive Session Example:
>
> ```bash
> $> ./my_blockchain
> No Backup Found: Starting New Blockchain
> [s0]> add node 12
> OK
> [s1]> add block 21 *
> OK
> [s1]> add node 13
> OK
> [-2]> sync
> OK
> [s2]> ls -l
> 12: 21
> 13: 21
> [s2]> quit
> Backing up blockchain...
> $> ./my_blockchain
> Restoring From Backup
> [s2]> ls -l
> 12: 21
> 13: 21
> [s2]>
> ```
>
> <br/>
>
> #### Available Rules Recap:
>
> ```bash
> make
> ```
>
> **Compiles the project** and generates the **`my_blockchain`** executable.
>
> <br/>
>
> ```bash
> make clean
> ```
>
> **Removes object files** (`.o`).
>
> <br/>
>
> ```bash
> make fclean
> ```
>
> **Removes object files** and the generated executable.
>
> <br/>
>
> ```bash
> make re
> ```
>
> Performs a **clean re-compilation**.

<br />
<br />

> [!WARNING]
> **Before executing the program:** Make sure to compile the project first by running the following command in your terminal:
>
> ```bash
> make
> ```

<br />
<br />
<br />

<div align="center">

<h2 id="download">{📥}\ Download</h2>

</div>

<br />

> ---
>
> #### Prerequisites:
> **Make sure** you have **installed** on your **system**:
>
> <br>
>
> <a href="https://code.visualstudio.com/docs/cpp/config-mingw" target="_blank" rel="noopener">
> <img src="./Readme_assets/GccBadge.svg" alt="GCC Badge" width="80" height="50" />
> </a>
>  ,
> &nbsp;
> <a href="https://docs.getbifrost.ai/deployment-guides/how-to/install-make" target="_blank" rel="noopener">
> <img src="./Readme_assets/MakeFileBadge.svg" alt="Makefile Badge" width="150" height="50" />
> </a>
> &nbsp;
> and
> &nbsp;
> <a href="https://learn.microsoft.com/fr-fr/windows/wsl/install" target="_blank" rel="noopener">
> <img src="./Readme_assets/WSLBadge.svg" alt="WSL Badge" width="80" height="50" />
> </a>
> (if you use Windows).
>
> <br>
> <br>
> <br>
> <br>
>
> To **compile the project**, run the following terminal command:
>
> ```bash
> make
> ```
>
> <br />
> <br />
>
> To **execute the program**:
>
> ```bash
> ./my_blockchain
> ```
>
> <br />
> <br />
>
> The project can be downloaded directly from **GitHub**.
>
> ---

<br />
<br />
<br />

| File | Description |
|:---:|:---|
| **Makefile** | Compiles all source files with strict flags and builds the `my_blockchain` executable. |
| **blockchain.h** | Centralizes project constants, error codes, data structures, and module prototypes. |
| **main.c** | Initializes the blockchain, restores backups, runs the interactive prompt loop, and cleans up on exit. |
| **chain.c** | Implements node and block linked-list operations, synchronization verification, and node syncing. |
| **commands.c** | Tokenizes user input, validates commands atomically, and dispatches operations. |
| **persistence.c** | Handles saving and restoring the blockchain state in `my_blockchain.bak`. |
| **utils.c** | Provides custom string utilities, unbuffered output, integer parsing, line reading, and error printing. |
| **README.md** | Provides full project documentation, code walkthroughs, usage instructions, and architecture overview. |

<br />
<br />

```text
{🗂️}: My_Blockchain/
|
├── [📁]Readme_assets/
│   └── *All the assets of the "[📖]/README.md"*
|
├── [🧩]/blockchain.h
├── [📄]/chain.c
├── [📄]/commands.c
├── [📄]/main.c
├── [⚙️]/Makefile
├── [📄]/persistence.c
├── [📖]/README.md
└── [📄]/utils.c
```

<br />
<br />

<div align="center">

```mermaid
flowchart TB

    Makefile[Makefile]
    Header[blockchain.h]

    Main[main.c] --> Obj1[main.o]
    Commands[commands.c] --> Obj2[commands.o]
    Chain[chain.c] --> Obj3[chain.o]
    Persistence[persistence.c] --> Obj4[persistence.o]
    Utils[utils.c] --> Obj5[utils.o]

    Header -.-> Main
    Header -.-> Commands
    Header -.-> Chain
    Header -.-> Persistence
    Header -.-> Utils

    Makefile --> Obj1
    Makefile --> Obj2
    Makefile --> Obj3
    Makefile --> Obj4
    Makefile --> Obj5

    Obj1 --> Executable(("my_blockchain 'Executable'"))
    Obj2 --> Executable
    Obj3 --> Executable
    Obj4 --> Executable
    Obj5 --> Executable

    style Makefile fill:#f5533b,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Header fill:#a770c9,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Executable fill:#232323,stroke:#F5F5F0,stroke-width:2px,color:#fff

    style Main fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Commands fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Chain fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Persistence fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Utils fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff

    style Obj1 fill:#455a64,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Obj2 fill:#455a64,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Obj3 fill:#455a64,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Obj4 fill:#455a64,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Obj5 fill:#455a64,stroke:#F5F5F0,stroke-width:2px,color:#fff
```

*"Project Composition"*

</div>

<br />
<br />
<br />
<br />
<br />
<br />

<div align="center">

<h2 id="future">{🌌}\ Future</h2>

</div>

<br />

> ---
>
> **Beyond Chain Management: Towards a Cryptographic Distributed Ledger**
>
> The current version of **`my_blockchain`** establishes a solid foundation for interactive node/block management, state synchronization, and disk persistence in C.
>
> Possible improvements include:
>
> * **Cryptographic Hash Chaining**: Compute SHA-256 block hashes linking each block to its predecessor to enforce tamper detection.
>
> <br>
>
> * **Transaction Payloads & Validation**: Store structured transactions inside blocks and validate block integrity before appending.
>
> <br>
>
> * **Indexed Node & Block Lookup**: Replace linear linked-list scans with hash tables to improve lookup and sync performance at scale.
>
> <br>
>
> * **Cross-Node Consensus Simulation**: Simulate network latency, conflict resolution, and longest-chain selection across distributed peers.
>
> <br>
>
> * **Automated Test Harness**: Expand regression testing with Valgrind leak checks, fuzzing on malformed backups, and stress benchmarks.
>
> <br>
>
> **The long-term goal is to evolve `my_blockchain` from an educational CLI chain manager into a verifiable, high-integrity blockchain engine while keeping the C architecture modular and leak-free.**
>
> ---

<br />
<br />
<br />
<br />
<br />
<br />

<div align="center">

<h2 id="credits">{📌}\ Credits</h2>

<br />

<p align="center">

<a href="https://github.com/EliasFCS" target="_blank" rel="noopener">
  <img src="./Readme_assets/CreditBadge.svg" alt="EliasFCS Badge" width="450" height="54" />
</a>

</div>
