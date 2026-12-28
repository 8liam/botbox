/* A file that the person gives to a bot: dropped on the window, or chosen in the panel of macOS. It is
 * read here, at once, because macOS lets the app read it only on this occasion. AppKit is called by name,
 * as in window.c. For the main thread. */
#include <objc/message.h>
#include <objc/runtime.h>
#include <stddef.h>
#include <stdint.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

enum { OK = 1, COPY = 1 };

/* What was given last, until the app asks for it. */
enum State { NOTHING = 0, READ = 1, TOO_BIG = 2, UNREADABLE = 3 };
static enum State state;
static id given_name;
static uint8_t *given_bytes;
static size_t given_length;
static size_t most_bytes;

extern void *botbox_window_named(const uint8_t *title, size_t length);
extern void botbox_wake(void *window);

static id ask(id object, const char *message) { return ((id(*)(id, SEL))objc_msgSend)(object, sel_registerName(message)); }

static id ask_with(id object, const char *message, id about) { return ((id(*)(id, SEL, id))objc_msgSend)(object, sel_registerName(message), about); }

static id text_of(const char *text) { return ((id(*)(id, SEL, const char *))objc_msgSend)((id)objc_getClass("NSString"), sel_registerName("stringWithUTF8String:"), text); }

static const char *letters_of(id text) { return text ? ((const char *(*)(id, SEL))objc_msgSend)(text, sel_registerName("UTF8String")) : NULL; }

static void forget(void) {
    if (given_name) ask(given_name, "release");
    free(given_bytes);
    given_name = NULL;
    given_bytes = NULL;
    given_length = 0;
    state = NOTHING;
}

/* Reads a file that is open. Not through its path again, for something else could lie there by then, and
 * no more than one byte over the limit, for it could still grow. */
static enum State read_open(int file) {
    struct stat found;
    if (fstat(file, &found) != 0 || !S_ISREG(found.st_mode)) return UNREADABLE;
    if ((uint64_t)found.st_size > most_bytes) return TOO_BIG;
    given_bytes = malloc(most_bytes + 1);
    if (!given_bytes) return UNREADABLE;
    while (given_length <= most_bytes) {
        ssize_t got = read(file, given_bytes + given_length, most_bytes + 1 - given_length);
        if (got < 0) return UNREADABLE;
        if (got == 0) return READ;
        given_length += (size_t)got;
    }
    return TOO_BIG;
}

static void read_file(id address) {
    forget();
    const char *path = letters_of(ask(address, "path"));
    state = UNREADABLE;
    /* A pipe must not keep the window waiting. */
    int file = path ? open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC) : -1;
    if (file < 0) return;
    state = read_open(file);
    close(file);
    if (state == READ) given_name = ask(ask(address, "lastPathComponent"), "retain");
}

/* The address of the file that is over the window, or nil when it is something else or more than one. */
static id dragged_file(id drag) {
    id kinds = ask_with((id)objc_getClass("NSArray"), "arrayWithObject:", (id)objc_getClass("NSURL"));
    id found = ((id(*)(id, SEL, id, id))objc_msgSend)(ask(drag, "draggingPasteboard"), sel_registerName("readObjectsForClasses:options:"), kinds, NULL);
    if (!found || ((unsigned long (*)(id, SEL))objc_msgSend)(found, sel_registerName("count")) != 1) return NULL;
    id address = ask(found, "firstObject");
    return ((BOOL(*)(id, SEL))objc_msgSend)(address, sel_registerName("isFileURL")) ? address : NULL;
}

static unsigned long drag_over(id self, SEL message, id drag) {
    (void)self, (void)message;
    return dragged_file(drag) ? COPY : 0;
}

static BOOL drag_ready(id self, SEL message, id drag) {
    (void)self, (void)message;
    return dragged_file(drag) != NULL;
}

static BOOL drag_done(id self, SEL message, id drag) {
    (void)message;
    id address = dragged_file(drag);
    if (!address) return NO;
    read_file(address);
    botbox_wake((void *)ask(self, "window"));
    return YES;
}

/* The window with this title takes files from now on. Bigger ones than `most` are not read. Returns 0 when
 * there is no such window. */
int32_t botbox_take_files(const uint8_t *title, size_t length, uint64_t most) {
    most_bytes = (size_t)most;
    id window = (id)botbox_window_named(title, length);
    /* The view that the library draws in. It lies over the others and fills the window. */
    Class kind = objc_getClass("UiMetalView");
    id views = window ? ask(ask(window, "contentView"), "subviews") : NULL, view = NULL;
    unsigned long count = views ? ((unsigned long (*)(id, SEL))objc_msgSend)(views, sel_registerName("count")) : 0;
    for (unsigned long at = 0; at < count; at++) {
        id one = ((id(*)(id, SEL, unsigned long))objc_msgSend)(views, sel_registerName("objectAtIndex:"), at);
        if (object_getClass(one) == kind) view = one;
    }
    if (!view) return 0;
    class_addMethod(kind, sel_registerName("draggingEntered:"), (IMP)drag_over, "Q@:@");
    class_addMethod(kind, sel_registerName("draggingUpdated:"), (IMP)drag_over, "Q@:@");
    class_addMethod(kind, sel_registerName("prepareForDragOperation:"), (IMP)drag_ready, "B@:@");
    class_addMethod(kind, sel_registerName("performDragOperation:"), (IMP)drag_done, "B@:@");
    ((void (*)(id, SEL, id))objc_msgSend)(view, sel_registerName("registerForDraggedTypes:"), ask_with((id)objc_getClass("NSArray"), "arrayWithObject:", text_of("public.file-url")));
    return 1;
}

/* Asks the person for a file and waits. */
void botbox_ask_file(void) {
    id panel = ask((id)objc_getClass("NSOpenPanel"), "openPanel");
    if (((long (*)(id, SEL))objc_msgSend)(panel, sel_registerName("runModal")) == OK) read_file(ask(panel, "URL"));
}

/* What was given since the last question. The name and the bytes go into the room for them, which has to
 * hold `most` bytes for the second. A name that is too long is cut. */
int32_t botbox_given(uint8_t *name, size_t name_room, uint64_t *name_length, uint8_t *data, size_t data_room, uint64_t *data_length) {
    enum State now = state;
    *name_length = *data_length = 0;
    if (now == READ) {
        const char *letters = letters_of(given_name);
        size_t length = letters ? strlen(letters) : 0;
        if (length > name_room) length = name_room;
        if (length) memcpy(name, letters, length);
        *name_length = length;
        length = given_length > data_room ? data_room : given_length;
        if (length) memcpy(data, given_bytes, length);
        *data_length = length;
    }
    forget();
    return now;
}

/* Whether something was given since the last question. */
int32_t botbox_is_given(void) { return state != NOTHING; }
