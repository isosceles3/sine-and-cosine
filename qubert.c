#include <X11/Xlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdint.h>
#include <math.h>

#define WINDOW_SIZE_X (640)
#define WINDOW_SIZE_Y (480)
#define WINDOW_SIZE (WINDOW_SIZE_X * WINDOW_SIZE_X)

int main(void)
{
        Display *display;
        Window window;
        Atom WM_DELETE_WINDOW;
        GC gc;
        XWindowAttributes windowAttributes;
        XImage *image;
        char data[WINDOW_SIZE * 4];
        int i, j;
        int x, y;
        float n = 0;
        float nn = 0;
        int stop = 0;

        srand(time(NULL));
        display = XOpenDisplay(NULL);
        if (display == NULL)
        {
                fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, "XOpenDisplay");
                return EXIT_FAILURE;
        }
        window = XCreateWindow(display, DefaultRootWindow(display), 0, 0, WINDOW_SIZE_X, WINDOW_SIZE_Y, 0, CopyFromParent, InputOutput, CopyFromParent, 0, NULL);
        XMapWindow(display, window);
        WM_DELETE_WINDOW = XInternAtom(display, "WM_DELETE_WINDOW", False);
        XSetWMProtocols(display, window, &WM_DELETE_WINDOW, 1);
        XGetWindowAttributes(display, window, &windowAttributes);
        gc = XCreateGC(display, window, 0, NULL);
        image = XCreateImage(display, windowAttributes.visual, windowAttributes.depth, ZPixmap, 0, data, WINDOW_SIZE_X, WINDOW_SIZE_Y, 32, WINDOW_SIZE_X * 4);
        printf("%s\n", "hello, world.");
        x = 0;
        y = 0;
        n = 0;
        nn = 0;
        nn += 0.01;
        while (!stop)
        {
                clock_t begin, end;
                while (XPending(display))
                {
                        XEvent event;
                        XNextEvent(display, &event);
                        switch (event.type)
                        {
                        case ClientMessage:
                                if (event.xclient.data.l[0] == WM_DELETE_WINDOW)
                                {
                                        stop = 1;
                                }
                                break;
                        }
                }
                XClearWindow(display, window);
                nn += 0.001;
                n = sin(nn) * 0.01;
                for (i = 0; i < WINDOW_SIZE_X; ++i)
                for (j = 0; j < WINDOW_SIZE_Y; ++j)
                        ((uint32_t *)data)[i + j * WINDOW_SIZE_X] = (int)(((x + i * cos(i * n)) / 64) + ((y + j * sin(j * n)) / 64)) % 2 ? 0 : 0xFFFFFFFF;

                XPutImage(display, window, gc, image, 0, 0, 0, 0, WINDOW_SIZE_X, WINDOW_SIZE_Y);

                end = clock();
                if ((end - begin) / CLOCKS_PER_SEC * 1000 < 16)
                {
                        usleep((16 - (begin - end) / CLOCKS_PER_SEC * 1000) * 1000);
                }
                ++x;
                ++y;
                begin = clock();
        }
        return 0;
}
