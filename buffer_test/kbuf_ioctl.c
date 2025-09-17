#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

// Matches bufferStruct layout from initializeDspKbuffer_2ac6c()
typedef struct {
    char device_name[32];   // "test" (from strcpy)
    int bufferSize;         // Offset 32 (0x20) - set to 0x4000 (16KB)
    int flag;               // Offset 36 (0x24) - set to 1
    int deviceID;           // Offset 40 (0x28) - appears unused in init but passed to snprintf
    int padding[2];         // Padding for offset 44-47
    void* base_address;     // Offset 48 (0x30) - from config_block_size
    // ... other fields omitted for brevity
} DeviceConfig;

int main() {
    int fd = open("/dev/kbuf-mgr-0", O_WRONLY);
    if (fd < 0) {
        perror("open failed");
        return 1;
    }

    DeviceConfig deviceConfig = {0};
    strncpy(deviceConfig.device_name, "test", sizeof(deviceConfig.device_name));
    deviceConfig.bufferSize = 0x4000;  // 16KB as in binary
    deviceConfig.flag = 1;
    deviceConfig.deviceID = 1;         // Example ID (not set in original init)
    deviceConfig.base_address = NULL;  // Should be from initialize_device_and_mmap_28d1c()

    int result = ioctl(fd, 0x100, &deviceConfig);
    if (result < 0) {
        perror("ioctl failed");
        close(fd);
        return 1;
    }

    printf("Ioctl success! Mapped device: /dev/kbuf-map-%d-%s\n", 
           deviceConfig.deviceID, deviceConfig.device_name);
    close(fd);
    return 0;
}
