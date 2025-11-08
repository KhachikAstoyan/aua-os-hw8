#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
  const char *filename = "log.txt";
  int fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
  if (fd < 0) {
    fprintf(stderr, "Error opening log file: %s\n", strerror(errno));
    return 1;
  }

  char input[512];
  ssize_t bytes_read = read(STDIN_FILENO, input, sizeof(input) - 1);
  if (bytes_read < 0) {
    fprintf(stderr, "Read error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }

  input[bytes_read] = '\0';
  if (bytes_read > 0 && input[bytes_read - 1] == '\n')
    input[bytes_read - 1] = '\0';

  char entry[600];
  pid_t pid = getpid();
  int len = snprintf(entry, sizeof(entry), "PID=%d: %s\n", pid, input);

  if (write(fd, entry, len) != len) {
    fprintf(stderr, "Write error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }

  off_t offset = lseek(fd, 0, SEEK_CUR);
  if (offset < 0) {
    fprintf(stderr, "lseek error: %s\n", strerror(errno));
    close(fd);
    return 1;
  }

  printf("Current file offset: %ld\n", (long)offset);

  // Even though O_APPEND forces all writes to the end of the file,
  // the file offset in by the kernel still moves logically
  // as if each write occurred sequentially
  close(fd);
  return 0;
}
