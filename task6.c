#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {
  const char *filename = "numbers.txt";
  int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd < 0) {
    fprintf(stderr, "Error opening file: %s\n", strerror(errno));
    return 1;
  }

  for (int i = 1; i <= 10; i++) {
    char line[8];
    int len = snprintf(line, sizeof(line), "%d\n", i);
    if (write(fd, line, len) != len) {
      fprintf(stderr, "Write error: %s\n", strerror(errno));
      close(fd);
      return 1;
    }
  }
  close(fd);

  fd = open(filename, O_RDWR);
  if (fd < 0) {
    fprintf(stderr, "Error reopening file: %s\n", strerror(errno));
    return 1;
  }

  off_t offset = 0;
  char buf;
  int line_count = 1;

  while (read(fd, &buf, 1) == 1) {
    if (line_count == 4)
      break;
    offset++;
    if (buf == '\n')
      line_count++;
  }

  if (line_count < 4) {
    fprintf(stderr, "File has fewer than 4 lines\n");
    close(fd);
    return 1;
  }

  off_t start_of_line4 = offset;
  off_t end_offset = lseek(fd, 0, SEEK_END);
  if (end_offset < 0) {
    fprintf(stderr, "lseek error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }

  size_t remainder_size = end_offset - start_of_line4;
  char *remainder = malloc(remainder_size + 1);
  if (!remainder) {
    fprintf(stderr, "Memory allocation failed\n");
    close(fd);
    return 1;
  }

  lseek(fd, start_of_line4, SEEK_SET);
  ssize_t bytes_read = read(fd, remainder, remainder_size);
  if (bytes_read < 0) {
    fprintf(stderr, "Read error: %s\n", strerror(errno));
    free(remainder);
    close(fd);
    return 1;
  }

  remainder[bytes_read] = '\0';

  const char *replacement = "100\n";
  lseek(fd, start_of_line4, SEEK_SET);
  if (write(fd, replacement, strlen(replacement)) !=
      (ssize_t)strlen(replacement)) {
    fprintf(stderr, "Write error: %s\n", strerror(errno));
    free(remainder);
    close(fd);
    return 1;
  }

  char *after_line = strchr(remainder, '\n');
  if (after_line)
    after_line++;

  if (after_line) {
    if (write(fd, after_line, strlen(after_line)) !=
        (ssize_t)strlen(after_line)) {
      fprintf(stderr, "Write error: %s\n", strerror(errno));
      free(remainder);
      close(fd);
      return 1;
    }
  }

  ftruncate(fd, lseek(fd, 0, SEEK_CUR));
  free(remainder);
  lseek(fd, 0, SEEK_SET);

  printf("Final file content:\n");
  char buffer[128];
  ssize_t n;
  while ((n = read(fd, buffer, sizeof(buffer))) > 0) {
    write(STDOUT_FILENO, buffer, n);
  }

  close(fd);
  return 0;
}
