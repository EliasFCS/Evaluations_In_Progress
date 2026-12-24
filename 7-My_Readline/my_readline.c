#include <stdlib.h>
#include <unistd.h>

extern int READLINE_READ_SIZE;

char *readline_storage = NULL;

size_t readline_strlen(const char *str)
{
    size_t len = 0;

    if (!str)
        return 0;
    while (str[len] != '\0')
        len++;
    return len;
}

void readline_copy_bytes(char *dst, const char *src, size_t count)
{
    size_t index = 0;

    while (index < count)
    {
        dst[index] = src[index];
        index++;
    }
}

char *readline_dup_range(const char *src, size_t len)
{
    char *copy = malloc(len + 1);

    if (!copy)
        return NULL;
    readline_copy_bytes(copy, src, len);
    copy[len] = '\0';
    return copy;
}

int readline_find_newline(const char *buf, size_t start, size_t len,
    size_t *index)
{
    while (start < len)
    {
        if (buf[start] == '\n')
        {
            *index = start;
            return 1;
        }
        start++;
    }
    return 0;
}

int readline_append_chunk(char **buf, size_t *len, size_t *cap,
    const char *chunk, size_t chunk_len)
{
    size_t max_size = (size_t)-1;
    size_t needed;
    size_t new_cap;
    char *new_buf;

    if (chunk_len > max_size - *len - 1)
        return 0;
    needed = *len + chunk_len + 1;
    if (needed > *cap)
    {
        new_cap = (*cap == 0) ? 64 : *cap;
        while (new_cap < needed)
        {
            if (new_cap > max_size / 2)
            {
                new_cap = needed;
                break;
            }
            new_cap *= 2;
        }
        new_buf = malloc(new_cap);
        if (!new_buf)
            return 0;
        if (*buf != NULL)
        {
            readline_copy_bytes(new_buf, *buf, *len);
            free(*buf);
        }
        *buf = new_buf;
        *cap = new_cap;
    }
    readline_copy_bytes(*buf + *len, chunk, chunk_len);
    *len += chunk_len;
    (*buf)[*len] = '\0';
    return 1;
}

char *readline_extract_line(char *buf, size_t len, int has_newline,
    size_t newline_index)
{
    char *line;
    size_t rem_len;

    if (!buf || len == 0)
    {
        free(buf);
        return NULL;
    }
    if (!has_newline)
    {
        line = readline_dup_range(buf, len);
        free(buf);
        return line;
    }
    line = readline_dup_range(buf, newline_index);
    if (!line)
    {
        free(buf);
        return NULL;
    }
    rem_len = len - newline_index - 1;
    if (rem_len > 0)
    {
        readline_storage = readline_dup_range(buf + newline_index + 1, rem_len);
        if (!readline_storage)
        {
            free(line);
            free(buf);
            return NULL;
        }
    }
    free(buf);
    return line;
}

void init_my_readline(void)
{
    free(readline_storage);
    readline_storage = NULL;
}

char *my_readline(int fd)
{
    char *buf;
    char *read_buffer;
    size_t len;
    size_t cap;
    size_t newline_index = 0;
    ssize_t bytes_read;
    int has_newline;

    if (fd < 0 || READLINE_READ_SIZE <= 0)
        return NULL;
    buf = readline_storage;
    readline_storage = NULL;
    len = readline_strlen(buf);
    has_newline = readline_find_newline(buf, 0, len, &newline_index);
    if (has_newline)
        return readline_extract_line(buf, len, 1, newline_index);
    read_buffer = malloc((size_t)READLINE_READ_SIZE);
    if (!read_buffer)
    {
        free(buf);
        return NULL;
    }
    cap = (buf != NULL) ? len + 1 : 0;
    while (!has_newline)
    {
        bytes_read = read(fd, read_buffer, (unsigned int)READLINE_READ_SIZE);
        if (bytes_read < 0)
        {
            free(read_buffer);
            free(buf);
            return NULL;
        }
        if (bytes_read == 0)
            break;
        if (!readline_append_chunk(&buf, &len, &cap, read_buffer,
                (size_t)bytes_read))
        {
            free(read_buffer);
            free(buf);
            return NULL;
        }
        has_newline = readline_find_newline(buf, len - (size_t)bytes_read, len,
            &newline_index);
    }
    free(read_buffer);
    return readline_extract_line(buf, len, has_newline, newline_index);
}