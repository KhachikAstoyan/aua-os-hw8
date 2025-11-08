#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {
  char src[256], dest[256];
  printf("Enter source file path: ");
  if (scanf("%255s", src) != 1) {
    fprintf(stderr, "Invalid input\n");
    return 1;
  }

  printf("Enter destination file path: ");
  if (scanf("%255s", dest) != 1) {
    fprintf(stderr, "Invalid input\n");
    return 1;
  }

  int fd_src = open(src, O_RDONLY);
  if (fd_src < 0) {
    fprintf(stderr, "Error opening source file: %s\n", strerror(errno));
    return 1;
  }

  int fd_dest = open(dest, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd_dest < 0) {
    fprintf(stderr, "Error opening destination file: %s\n", strerror(errno));
    close(fd_src);
    return 1;
  }

  char buffer[4096];
  ssize_t bytes_read, bytes_written, total = 0;

  while ((bytes_read = read(fd_src, buffer, sizeof(buffer))) > 0) {
    bytes_written = write(fd_dest, buffer, bytes_read);
    if (bytes_written != bytes_read) {
      fprintf(stderr, "Write error: %s\n", strerror(errno));
      close(fd_src);
      close(fd_dest);
      return 1;
    }
    total += bytes_written;
  }

  if (bytes_read < 0) {
    fprintf(stderr, "Read error: %s\n", strerror(errno));
  } else {
    printf("Total bytes copied: %zd\n", total);
  }

  close(fd_src);
  close(fd_dest);
  return 0;
}
