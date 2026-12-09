#include "my_tar.h"

static int	set_mode(t_mode *target, t_mode chosen)
{
	if (*target != MODE_NONE && *target != chosen)
	{
		put_err("my_tar: Cannot specify more than one mode\n");
		return (1);
	}
	*target = chosen;
	return (0);
}

static int	parse_args(int argc, char **argv, t_opts *opts)
{
	int	i;
	int	j;

	tar_memset(opts, 0, sizeof(*opts));
	opts->argc = argc;
	opts->argv = argv;
	i = 1;
	while (i < argc && argv[i][0] == '-' && argv[i][1] != '\0')
	{
		if (tar_strcmp(argv[i], "--") == 0)
		{
			i++;
			break ;
		}
		j = 1;
		while (argv[i][j] != '\0')
		{
			if (argv[i][j] == 'c' || argv[i][j] == 'r' || argv[i][j] == 't'
				|| argv[i][j] == 'u' || argv[i][j] == 'x')
			{
				t_mode	chosen;

				if (argv[i][j] == 'c')
					chosen = MODE_CREATE;
				else if (argv[i][j] == 'r')
					chosen = MODE_APPEND;
				else if (argv[i][j] == 't')
					chosen = MODE_LIST;
				else if (argv[i][j] == 'u')
					chosen = MODE_UPDATE;
				else
					chosen = MODE_EXTRACT;
				if (set_mode(&opts->mode, chosen) != 0)
					return (1);
			}
			else if (argv[i][j] == 'f')
			{
				if (argv[i][j + 1] != '\0')
				{
					opts->file = &argv[i][j + 1];
					break ;
				}
				if (i + 1 >= argc)
				{
					put_err("my_tar: option requires an argument -- 'f'\n");
					return (1);
				}
				opts->file = argv[++i];
				break ;
			}
			else
			{
				put_err2("my_tar: invalid option -- '", (char [2]){argv[i][j], '\0'});
				put_err("'\n");
				return (1);
			}
			j++;
		}
		i++;
	}
	opts->arg_start = i;
	if (opts->mode == MODE_NONE)
	{
		put_err("my_tar: Must specify one of -c, -r, -t, -u, -x\n");
		return (1);
	}
	if ((opts->mode == MODE_APPEND || opts->mode == MODE_UPDATE)
		&& opts->file == NULL)
	{
		put_err("my_tar: -f option is required for -r and -u\n");
		return (1);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_opts	opts;

	if (parse_args(argc, argv, &opts) != 0)
		return (1);
	if (opts.mode == MODE_CREATE)
		return (run_create(&opts));
	if (opts.mode == MODE_APPEND)
		return (run_append_or_update(&opts, 0));
	if (opts.mode == MODE_UPDATE)
		return (run_append_or_update(&opts, 1));
	if (opts.mode == MODE_LIST)
		return (run_list(&opts));
	if (opts.mode == MODE_EXTRACT)
		return (run_extract(&opts));
	return (1);
}