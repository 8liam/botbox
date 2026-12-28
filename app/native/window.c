/* Where the window of the app stands between two starts. AppKit keeps it, but only for a window that
 * asks. It is called by name, so the daemon, which has no window, does not load AppKit. */
#include <objc/message.h>
#include <objc/runtime.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    double x, y, width, height;
} Frame;

enum { TITLE_ROOM = 128 };

static id ask(id object, const char *message) {
    return ((id(*)(id, SEL))objc_msgSend)(object, sel_registerName(message));
}

static Frame bounds_of(id view) {
    SEL bounds = sel_registerName("bounds");
#if defined(__x86_64__)
    Frame frame;
    ((void (*)(Frame *, id, SEL))objc_msgSend_stret)(&frame, view, bounds);
    return frame;
#else
    return ((Frame(*)(id, SEL))objc_msgSend)(view, bounds);
#endif
}

/* The window with this title goes to where it was last, and its place is kept from now on. Writes
 * the size of what is in it. Returns 0 when there is no such window. For the main thread. */
int32_t botbox_keep_window(const uint8_t *title, size_t length, double *width, double *height) {
    char wanted[TITLE_ROOM];
    Class application = objc_getClass("NSApplication");
    if (!application || length >= sizeof wanted) return 0;
    memcpy(wanted, title, length);
    wanted[length] = 0;

    id windows = ask(ask((id)application, "sharedApplication"), "windows");
    unsigned long count = ((unsigned long (*)(id, SEL))objc_msgSend)(windows, sel_registerName("count"));
    for (unsigned long at = 0; at < count; at++) {
        id window = ((id(*)(id, SEL, unsigned long))objc_msgSend)(windows, sel_registerName("objectAtIndex:"), at);
        id name = ask(window, "title");
        const char *text = ((const char *(*)(id, SEL))objc_msgSend)(name, sel_registerName("UTF8String"));
        if (!text || strcmp(text, wanted) != 0) continue;
        ((BOOL(*)(id, SEL, id))objc_msgSend)(window, sel_registerName("setFrameAutosaveName:"), name);
        Frame inside = bounds_of(ask(window, "contentView"));
        *width = inside.width;
        *height = inside.height;
        return 1;
    }
    return 0;
}
