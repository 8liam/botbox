/* The panel that asks where a file goes. AppKit is called by name, as in window.c. For the main thread. */
#include <objc/message.h>
#include <objc/runtime.h>
#include <stddef.h>
#include <stdint.h>

enum { UTF8 = 4, OK = 1 };

static id ask(id object, const char *message) { return ((id(*)(id, SEL))objc_msgSend)(object, sel_registerName(message)); }

static id ask_with(id object, const char *message, id about) { return ((id(*)(id, SEL, id))objc_msgSend)(object, sel_registerName(message), about); }

static id text_of(const uint8_t *bytes, size_t length) {
    id room = ask((id)objc_getClass("NSString"), "alloc");
    id text = ((id(*)(id, SEL, const void *, size_t, unsigned long))objc_msgSend)(room, sel_registerName("initWithBytes:length:encoding:"), bytes, length, UTF8);
    return ask(text, "autorelease");
}

/* 1 when the copy is written, 0 when the person closed the panel, -1 when the file is gone or could not be
 * written. */
int32_t botbox_save_copy(const uint8_t *from, size_t from_length, const uint8_t *name, size_t name_length) {
    id data = ask_with((id)objc_getClass("NSData"), "dataWithContentsOfFile:", text_of(from, from_length));
    if (!data) return -1;
    id panel = ask((id)objc_getClass("NSSavePanel"), "savePanel");
    ((void (*)(id, SEL, id))objc_msgSend)(panel, sel_registerName("setNameFieldStringValue:"), text_of(name, name_length));
    if (((long (*)(id, SEL))objc_msgSend)(panel, sel_registerName("runModal")) != OK) return 0;
    /* Not through a second file beside it: the person allowed only this one. */
    return ((BOOL(*)(id, SEL, id, BOOL))objc_msgSend)(data, sel_registerName("writeToURL:atomically:"), ask(panel, "URL"), NO) ? 1 : -1;
}
