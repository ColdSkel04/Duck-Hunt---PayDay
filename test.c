#include "csfml.h"
#include "my.h"


sfRenderWindow *create_window(const char *title, int lar, int long)
{
    sfWindow *window = 0;
    sfVideoMode size = 0;

    size.y = 1080f;
    size.x = 1920f;
    sfWindow_create(size, window);
    return window;
}