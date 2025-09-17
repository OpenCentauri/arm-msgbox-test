#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdint.h>

#define BUFFER_SIZE 0x4000  // 16KB

int main() {
    // Open the mapped device
    int map_fd = open("/dev/dsp_debug", O_RDONLY);
    if (map_fd < 0) {
        perror("open failed");
        return 1;
    }

    // mmap the buffer
    void *mapped_addr = mmap(NULL, BUFFER_SIZE, PROT_READ, MAP_SHARED, map_fd, 0);
    if (mapped_addr == MAP_FAILED) {
        perror("mmap failed");
        close(map_fd);
        return 1;
    }

    // Read and print data
    printf("DSP Buffer Contents:\n");
    for (int i = 0; i < BUFFER_SIZE; i++) {
        printf("%02x ", ((unsigned char *)mapped_addr)[i]);
        if ((i + 1) % 16 == 0) printf("\n");
    }

    // Cleanup
    munmap(mapped_addr, BUFFER_SIZE);
    close(map_fd);
    return 0;
}
