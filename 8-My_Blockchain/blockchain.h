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
