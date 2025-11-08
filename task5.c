#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {
  const char *filename = "sparse.bin";
  int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd < 0) {
    fprintf(stderr, "Error opening file: %s\n", strerror(errno));
    return 1;
  }

  const char *start = "START";
  if (write(fd, start, 5) != 5) {
    fprintf(stderr, "Write error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }

  if (lseek(fd, 1024 * 1024, SEEK_CUR) < 0) {
    fprintf(stderr, "lseek error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }

  const char *end = "END";
  if (write(fd, end, 3) != 3) {
    fprintf(stderr, "Write error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }

  close(fd);

  fd = open(filename, O_RDONLY);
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

  printf("Apparent file size: %ld bytes\n", (long)size);

  // Sparse files reserve only actual written blocks on disk.
  // The skipped 1 mb region contains no real data and does not consume disk
  // space
  close(fd);
  return 0;
}
