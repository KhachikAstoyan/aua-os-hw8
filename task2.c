#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {
  const char *filename = "data.txt";
  const char *text = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd < 0) {
    fprintf(stderr, "Error opening file: %s\n", strerror(errno));
    return 1;
  }

  ssize_t written = write(fd, text, 26);
  if (written != 26) {
    fprintf(stderr, "Write error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }
  close(fd);

  fd = open(filename, O_RDWR);
  if (fd < 0) {
    fprintf(stderr, "Error reopening file: %s\n", strerror(errno));
    return 1;
  }

  off_t size = lseek(fd, 0, SEEK_END);
  if (size < 0) {
    fprintf(stderr, "lseek error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }
  printf("Original size: %ld bytes\n", (long)size);

  if (ftruncate(fd, 10) < 0) {
    fprintf(stderr, "ftruncate error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }

  off_t new_size = lseek(fd, 0, SEEK_END);
  if (new_size < 0) {
    fprintf(stderr, "lseek error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }
  printf("Truncated size: %ld bytes\n", (long)new_size);

  if (lseek(fd, 0, SEEK_SET) < 0) {
    fprintf(stderr, "lseek rewind error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }

  char buffer[64];
  ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
  if (bytes_read < 0) {
    fprintf(stderr, "Read error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }

  buffer[bytes_read] = '\0';
  printf("Remaining content: %s\n", buffer);

  close(fd);
  return 0;
}
