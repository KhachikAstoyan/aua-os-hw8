#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {
  char path1[256], path2[256];
  printf("Enter first file path: ");
  if (scanf("%255s", path1) != 1) {
    fprintf(stderr, "Invalid input\n");
    return 1;
  }

  printf("Enter second file path: ");
  if (scanf("%255s", path2) != 1) {
    fprintf(stderr, "Invalid input\n");
    return 1;
  }

  int fd1 = open(path1, O_RDONLY);
  if (fd1 < 0) {
    fprintf(stderr, "Error opening %s: %s\n", path1, strerror(errno));
    return 1;
  }

  int fd2 = open(path2, O_RDONLY);
  if (fd2 < 0) {
    fprintf(stderr, "Error opening %s: %s\n", path2, strerror(errno));
    close(fd1);
    return 1;
  }

  unsigned char buf1[4096], buf2[4096];
  ssize_t r1, r2;
  off_t byte_index = 0;

  while (1) {
    r1 = read(fd1, buf1, sizeof(buf1));
    r2 = read(fd2, buf2, sizeof(buf2));

    if (r1 < 0 || r2 < 0) {
      fprintf(stderr, "Read error: %s\n", strerror(errno));
      close(fd1);
      close(fd2);
      return 1;
    }

    if (r1 == 0 && r2 == 0) {
      printf("Files are identical\n");
      close(fd1);
      close(fd2);
      return 0;
    }

    ssize_t min_read = r1 < r2 ? r1 : r2;
    for (ssize_t i = 0; i < min_read; i++) {
      if (buf1[i] != buf2[i]) {
        printf("Files differ at byte %lld\n", (long long)(byte_index + i));
        close(fd1);
        close(fd2);
        return 1;
      }
    }

    if (r1 != r2) {
      printf("Files differ at byte %lld\n", (long long)(byte_index + min_read));
      close(fd1);
      close(fd2);
      return 1;
    }

    byte_index += min_read;
  }

  close(fd1);
  close(fd2);
  return 0;
}
