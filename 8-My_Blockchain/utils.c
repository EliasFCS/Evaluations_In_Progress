#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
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

int	parse_int(const char *s, int *out)
{
	int		i;
	int		sign;
	long	val;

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
	val = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		val = val * 10 + (s[i] - '0');
		i++;
	}
	*out = (int)(val * sign);
	return (1);
}

static int	grow_buffer(char **buf, int *cap, int needed)
{
	int		new_cap;
	char	*new_buf;
	int		i;

	if (needed < *cap)
		return (1);
	new_cap = (*cap == 0) ? 128 : *cap * 2;
	while (new_cap <= needed)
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
			*eof = 1;
			if (len == 0)
			{
				free(buf);
				return (NULL);
			}
			break ;
		}
		if (n < 0)
		{
			free(buf);
			return (NULL);
		}
		if (ch == '\n')
			break ;
		if (!grow_buffer(&buf, &cap, len + 2))
		{
			free(buf);
			return (NULL);
		}
		buf[len++] = ch;
	}
	if (!grow_buffer(&buf, &cap, len + 1))
	{
		free(buf);
		return (NULL);
	}
	buf[len] = '\0';
	return (buf);
}

int	print_err(int code)
{
	if (code == ERR_RESOURCES)
		printf("nok: no more resources available on the computer\n");
	else if (code == ERR_NODE_EXISTS)
		printf("nok: this node already exists\n");
	else if (code == ERR_BLOCK_EXISTS)
		printf("nok: this block already exists\n");
	else if (code == ERR_NO_NODE)
		printf("nok: node doesn't exist\n");
	else if (code == ERR_NO_BLOCK)
		printf("nok: block doesn't exist\n");
	else
		printf("nok: command not found\n");
	return (code);
}