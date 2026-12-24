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
