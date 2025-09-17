#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define RPMSG_DEV "/dev/rpmsg0"
#define BUF_SIZE 128

int main() {
    int fd = open(RPMSG_DEV, O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Send a message to the DSP
    const char *msg = "Hello DSP!";
    if (write(fd, msg, strlen(msg)) < 0) {
        perror("write");
        close(fd);
        return 1;
    }
    printf("Sent: %s\n", msg);

    // Read a response from the DSP
    char buf[BUF_SIZE] = {0};
    int n = read(fd, buf, BUF_SIZE - 1);
    if (n < 0) {
        perror("read");
        close(fd);
        return 1;
    }
    buf[n] = '\0';
    printf("Received: %s\n", buf);

    close(fd);
    return 0;
}
