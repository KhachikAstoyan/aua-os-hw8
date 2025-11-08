#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {
  char path[256];
  printf("Enter file path: ");
  if (scanf("%255s", path) != 1) {
    fprintf(stderr, "Invalid input\n");
    return 1;
  }

  int fd = open(path, O_RDONLY);
  if (fd < 0) {
    fprintf(stderr, "Error opening file: %s\n", strerror(errno));
    return 1;
  }

  off_t size = lseek(fd, 0, SEEK_END);
  if (size < 0) {
    fprintf(stderr, "lseek error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }

  if (size == 0) {
    printf("\n");
    close(fd);
    return 0;
  }

  char ch;
  for (off_t i = size - 1; i >= 0; i--) {
    if (lseek(fd, i, SEEK_SET) < 0) {
      fprintf(stderr, "lseek error: %s\n", strerror(errno));
      close(fd);
      return 1;
    }

    ssize_t bytes_read = read(fd, &ch, 1);
    if (bytes_read != 1) {
      fprintf(stderr, "read error: %s\n", strerror(errno));
      close(fd);
      return 1;
    }

    if (write(STDOUT_FILENO, &ch, 1) != 1) {
      fprintf(stderr, "write error: %s\n", strerror(errno));
      close(fd);
      return 1;
    }
  }

  write(STDOUT_FILENO, "\n", 1);
  close(fd);
  return 0;
}
