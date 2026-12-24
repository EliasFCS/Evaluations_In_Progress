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
