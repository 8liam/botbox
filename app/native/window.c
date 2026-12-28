/* What the window of the app asks of AppKit and the library does not offer. AppKit is called by name, so
 * the daemon, which has no window, does not load it. */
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

/* The window with this title, or nil. For the main thread, like all that follows. */
static id window_named(const uint8_t *title, size_t length) {
    char wanted[TITLE_ROOM];
    Class application = objc_getClass("NSApplication");
    if (!application || length >= sizeof wanted) return NULL;
    memcpy(wanted, title, length);
    wanted[length] = 0;

    id windows = ask(ask((id)application, "sharedApplication"), "windows");
    unsigned long count = ((unsigned long (*)(id, SEL))objc_msgSend)(windows, sel_registerName("count"));
    for (unsigned long at = 0; at < count; at++) {
        id window = ((id(*)(id, SEL, unsigned long))objc_msgSend)(windows, sel_registerName("objectAtIndex:"), at);
        const char *text = ((const char *(*)(id, SEL))objc_msgSend)(ask(window, "title"), sel_registerName("UTF8String"));
        if (text && strcmp(text, wanted) == 0) return window;
    }
    return NULL;
}

/* The same for the other files here. */
void *botbox_window_named(const uint8_t *title, size_t length) { return (void *)window_named(title, length); }

/* The window goes to where it was last, and its place is kept from now on. Writes the size of what is
 * in it. Returns 0 when there is no such window. */
int32_t botbox_keep_window(const uint8_t *title, size_t length, double *width, double *height) {
    id window = window_named(title, length);
    if (!window) return 0;
    ((BOOL(*)(id, SEL, id))objc_msgSend)(window, sel_registerName("setFrameAutosaveName:"), ask(window, "title"));
    Frame inside = bounds_of(ask(window, "contentView"));
    *width = inside.width;
    *height = inside.height;
    return 1;
}

static BOOL hide_instead(id self, SEL message, id window) {
    (void)self, (void)message, (void)window;
    id application = ask((id)objc_getClass("NSApplication"), "sharedApplication");
    ((void (*)(id, SEL, id))objc_msgSend)(application, sel_registerName("hide:"), NULL);
    return NO;
}

/* Closing the window hides the app from now on, and a click on its icon in the Dock shows it again.
 * Quit still ends it. Returns 0 when there is no such window. */
int32_t botbox_close_hides(const uint8_t *title, size_t length) {
    id window = window_named(title, length);
    id listener = window ? ask(window, "delegate") : NULL;
    Method closing = listener ? class_getInstanceMethod(object_getClass(listener), sel_registerName("windowShouldClose:")) : NULL;
    if (!closing) return 0;
    method_setImplementation(closing, (IMP)hide_instead);
    return 1;
}
