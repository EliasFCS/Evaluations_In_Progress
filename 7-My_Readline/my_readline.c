#include <stdlib.h>
#include <unistd.h>

extern int READLINE_READ_SIZE;

char *storage = NULL;

static size_t my_strlen(const char *s)
{
    size_t length = 0;

    if (!s)
        return 0;
    while (s[length] != '\0')
        length++;
    return length;
}

static char *my_strndup(const char *s, size_t max_chars)
{
    char *copy = malloc(max_chars + 1);
    size_t src_index = 0;

    if (!copy)
        return NULL;
    while (src_index < max_chars && s[src_index] != '\0') {
        copy[src_index] = s[src_index];
        src_index++;
    }
    copy[src_index] = '\0';
    return copy;
}

static char *my_strjoin_buf(char *existing, const char *chunk, ssize_t chunk_len)
{
    size_t existing_len = my_strlen(existing);
    size_t append_len = (size_t)chunk_len;
    char *joined = malloc(existing_len + append_len + 1);
    size_t existing_index = 0;
    size_t chunk_index = 0;

    if (!joined) {
        free(existing);
        return NULL;
    }
    while (existing_index < existing_len) {
        joined[existing_index] = existing[existing_index];
        existing_index++;
    }
    while (chunk_index < append_len) {
        joined[existing_index + chunk_index] = chunk[chunk_index];
        chunk_index++;
    }
    joined[existing_index + chunk_index] = '\0';
    free(existing);
    return joined;
}

static ssize_t find_newline(const char *s)
{
    ssize_t char_index = 0;

    if (!s)
        return -1;
    while (s[char_index] != '\0') {
        if (s[char_index] == '\n')
            return char_index;
        char_index++;
    }
    return -1;
}

void init_my_readline(void)
{
    if (storage != NULL) {
        free(storage);
        storage = NULL;
    }
}

char *my_readline(int fd)
{
    char *read_buffer;
    ssize_t bytes_read;
    ssize_t newline_index;
    char *line;
    char *remainder;

    if (fd < 0 || READLINE_READ_SIZE <= 0)
        return NULL;

    read_buffer = malloc((size_t)READLINE_READ_SIZE);
    if (!read_buffer)
        return NULL;

    while (find_newline(storage) == -1) {
        bytes_read = read(fd, read_buffer, (size_t)READLINE_READ_SIZE);
        if (bytes_read < 0) {
            free(read_buffer);
            return NULL;
        }
        if (bytes_read == 0)
            break;
        storage = my_strjoin_buf(storage, read_buffer, bytes_read);
        if (!storage) {
            free(read_buffer);
            return NULL;
        }
    }
    free(read_buffer);

    if (storage == NULL || storage[0] == '\0') {
        free(storage);
        storage = NULL;
        return NULL;
    }

    newline_index = find_newline(storage);
    if (newline_index != -1) {
        line = my_strndup(storage, (size_t)newline_index);
        if (!line)
            return NULL;
        if (storage[newline_index + 1] != '\0') {
            remainder = my_strndup(storage + newline_index + 1,
                my_strlen(storage + newline_index + 1));
            free(storage);
            storage = remainder;
            if (!storage) {
                free(line);
                return NULL;
            }
        } else {
            free(storage);
            storage = NULL;
        }
        return line;
    }

    line = storage;
    storage = NULL;
    return line;
}