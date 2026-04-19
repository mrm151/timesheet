#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <linux/input.h>
#include <string.h>
#include <stdio.h>

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/keyboard.h>
#include <linux/input.h>
#include <linux/init.h>


#include "PAL.hpp"


bool LinuxKeys::IsKeyPressed()
{
    return false;
}


int main(void)
{
    const char *dev = "/dev/input/by-path/pci-0000:00:14.0-usb-0:4:1.0-event-kbd";
    struct input_event ev;
    ssize_t n;
    int fd;

    fd = open(dev, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "Cannot open %s: %s.\n", dev, strerror(errno));
        return EXIT_FAILURE;
    }
// Source - https://stackoverflow.com/a
// Posted by Nominal Animal
// Retrieved 2025-12-23, License - CC BY-SA 3.0

    while (1) {
    n = read(fd, &ev, sizeof ev);
    if (n == (ssize_t)-1) {
        if (errno == EINTR)
            continue;
        else
            break;
    } else
    if (n != sizeof ev) {
        errno = EIO;
        break;
    }
// Source - https://stackoverflow.com/a
// Posted by Nominal Animal
// Retrieved 2025-12-23, License - CC BY-SA 3.0

    if (ev.type == EV_KEY && ev.value > 0 && ev.value <= 2)
        printf("%d 0x%04x (%d, %c)\n", ev.value, (int)ev.code, (int)ev.code, (int)ev.code);

    }
    fflush(stdout);
    fprintf(stderr, "%s.\n", strerror(errno));
    return EXIT_FAILURE;
}

