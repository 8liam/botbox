/* Items of the app in the menu bar, which the library makes and keeps for itself. An item shows its
 * keys, and a click on it sends these keys to the window. The keys themselves pass by the menus, so
 * the window hears them once. AppKit is called by name, as in window.c. All of it is for the main thread. */
#include <objc/message.h>
#include <objc/runtime.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    double x, y;
} Place;

enum { UTF8 = 4, KEY_DOWN = 10, NO_KEY = 0xFFFF, SHIFT = 1 << 17, COMMAND = 1 << 20 };

/* Bit N says whether the item with the number N can be clicked now. */
static uint64_t allowed;

static id ask(id object, const char *message) {
    return ((id(*)(id, SEL))objc_msgSend)(object, sel_registerName(message));
}

static id ask_with(id object, const char *message, id about) {
    return ((id(*)(id, SEL, id))objc_msgSend)(object, sel_registerName(message), about);
}

static void tell(id object, const char *message, id about) {
    ((void (*)(id, SEL, id))objc_msgSend)(object, sel_registerName(message), about);
}

static BOOL says_yes(id object, const char *message) {
    return ((BOOL(*)(id, SEL))objc_msgSend)(object, sel_registerName(message));
}

static long number_of(id object, const char *message) {
    return ((long (*)(id, SEL))objc_msgSend)(object, sel_registerName(message));
}

static void set_number(id object, const char *message, long number) {
    ((void (*)(id, SEL, long))objc_msgSend)(object, sel_registerName(message), number);
}

static id application(void) { return ask((id)objc_getClass("NSApplication"), "sharedApplication"); }

static id text_of(const uint8_t *bytes, size_t length) {
    id room = ask((id)objc_getClass("NSString"), "alloc");
    id text = ((id(*)(id, SEL, const void *, size_t, unsigned long))objc_msgSend)(room, sel_registerName("initWithBytes:length:encoding:"), bytes, length, UTF8);
    return ask(text, "autorelease");
}

/* The window that hears the keys. When it lies in the Dock it comes up first. */
static id hearing_window(void) {
    id window = ask(application(), "keyWindow");
    id windows = ask(application(), "windows");
    for (long at = 0; !window && at < number_of(windows, "count"); at++) {
        id one = ((id(*)(id, SEL, long))objc_msgSend)(windows, sel_registerName("objectAtIndex:"), at);
        if (!says_yes(one, "isMiniaturized")) continue;
        tell(one, "deminiaturize:", NULL);
        tell(one, "makeKeyAndOrderFront:", NULL);
        window = one;
    }
    return window;
}

/* Sends a key to a window as if it was typed. */
static void post_key(id window, id keys, unsigned long with) {
    id event = ((id(*)(id, SEL, unsigned long, Place, unsigned long, double, long, id, id, id, BOOL, unsigned short))objc_msgSend)(
        (id)objc_getClass("NSEvent"),
        sel_registerName("keyEventWithType:location:modifierFlags:timestamp:windowNumber:context:characters:charactersIgnoringModifiers:isARepeat:keyCode:"),
        KEY_DOWN, (Place){0, 0}, with, 0, number_of(window, "windowNumber"), NULL, keys, keys, NO, NO_KEY);
    ((void (*)(id, SEL, id, BOOL))objc_msgSend)(application(), sel_registerName("postEvent:atStart:"), event, NO);
}

/* Wakes the loop with a key that means nothing. */
void botbox_wake(void *window) {
    static const uint8_t f35[] = {0xEF, 0x9C, 0xA6};
    post_key((id)window, text_of(f35, sizeof f35), 0);
}

static void send_keys(id self, SEL message, id item) {
    (void)self, (void)message;
    id window = hearing_window();
    if (!window) return;
    id keys = ask(item, "keyEquivalent");
    post_key(window, keys, (unsigned long)number_of(item, "keyEquivalentModifierMask"));
}

static BOOL is_allowed(id self, SEL message, id item) {
    (void)self, (void)message;
    return (allowed >> number_of(item, "tag")) & 1;
}

/* The menu under the pointer while it is filled and shown, and what was taken from it. */
static id popup;
static int32_t taken;

/* The items of the app in the menu of its icon in the Dock, and what was taken from it last. */
static id dock;
static int32_t dock_taken = -1;

static void take(id self, SEL message, id item) {
    (void)self, (void)message;
    taken = (int32_t)number_of(item, "tag");
}

/* Brings the app and its window to the front, and wakes the loop with a key that means nothing. */
static void take_dock(id self, SEL message, id item) {
    (void)self, (void)message;
    dock_taken = (int32_t)number_of(item, "tag");
    id app = application(), windows = ask(app, "windows");
    tell(app, "unhide:", NULL);
    ((void (*)(id, SEL, BOOL))objc_msgSend)(app, sel_registerName("activateIgnoringOtherApps:"), YES);
    for (long at = 0; at < number_of(windows, "count"); at++) {
        id window = ((id(*)(id, SEL, long))objc_msgSend)(windows, sel_registerName("objectAtIndex:"), at);
        if (!says_yes(window, "isMiniaturized") && !says_yes(window, "canBecomeMainWindow")) continue;
        tell(window, "deminiaturize:", NULL);
        tell(window, "makeKeyAndOrderFront:", NULL);
        botbox_wake((void *)window);
        return;
    }
}

static id dock_menu(id self, SEL message, id app) {
    (void)self, (void)message, (void)app;
    return dock;
}

/* What the items of the app belong to. */
static id sender(void) {
    static id only;
    if (!only) {
        Class made = objc_allocateClassPair(objc_getClass("NSObject"), "BotboxMenuSender", 0);
        class_addMethod(made, sel_registerName("sendKeys:"), (IMP)send_keys, "v@:@");
        class_addMethod(made, sel_registerName("take:"), (IMP)take, "v@:@");
        class_addMethod(made, sel_registerName("takeDock:"), (IMP)take_dock, "v@:@");
        class_addMethod(made, sel_registerName("validateMenuItem:"), (IMP)is_allowed, "B@:@");
        objc_registerClassPair(made);
        only = ask(ask((id)made, "alloc"), "init");
    }
    return only;
}

/* A key of an item of the app goes on to the window, and so does all that an item sent, or it would send
 * it again. Other keys are for the menu. */
static BOOL passes_ours(id self, SEL message, id event) {
    if ((unsigned short)number_of(event, "keyCode") == NO_KEY) return NO;
    id items = ask(self, "itemArray");
    id key = ((id(*)(id, SEL, unsigned long))objc_msgSend)(event, sel_registerName("charactersByApplyingModifiers:"), 0);
    for (long at = 0; key && at < number_of(items, "count"); at++) {
        id item = ((id(*)(id, SEL, long))objc_msgSend)(items, sel_registerName("objectAtIndex:"), at);
        if (ask(item, "target") != sender()) continue;
        if (((BOOL(*)(id, SEL, id))objc_msgSend)(ask(item, "keyEquivalent"), sel_registerName("isEqualToString:"), key)) return NO;
    }
    IMP own = class_getMethodImplementation(objc_getClass("NSMenu"), message);
    return ((BOOL(*)(id, SEL, id))own)(self, message, event);
}

static void let_keys_pass(id menu) {
    static Class passing;
    if (!passing) {
        Class plain = objc_getClass("NSMenu");
        SEL performing = sel_registerName("performKeyEquivalent:");
        passing = objc_allocateClassPair(plain, "BotboxMenu", 0);
        class_addMethod(passing, performing, (IMP)passes_ours, method_getTypeEncoding(class_getInstanceMethod(plain, performing)));
        objc_registerClassPair(passing);
    }
    object_setClass(menu, passing);
}

static id menu_named(id title) {
    id bar = ask(application(), "mainMenu");
    id items = bar ? ask(bar, "itemArray") : NULL;
    for (long at = 0; items && at < number_of(items, "count"); at++) {
        id menu = ask(((id(*)(id, SEL, long))objc_msgSend)(items, sel_registerName("objectAtIndex:"), at), "submenu");
        if (menu && ((BOOL(*)(id, SEL, id))objc_msgSend)(ask(menu, "title"), sel_registerName("isEqualToString:"), title)) return menu;
    }
    return NULL;
}

static void insert(id menu, id item, long at) {
    ((void (*)(id, SEL, id, long))objc_msgSend)(menu, sel_registerName("insertItem:atIndex:"), item, at);
}

/* A new menu at this place of the bar, counted from the left. */
void botbox_menu(const uint8_t *title, size_t length, int64_t at) {
    id bar = ask(application(), "mainMenu");
    if (!bar || at < 0 || at > number_of(bar, "numberOfItems")) return;
    id menu = ask(ask_with(ask((id)objc_getClass("NSMenu"), "alloc"), "initWithTitle:", text_of(title, length)), "autorelease");
    id item = ask(ask(ask((id)objc_getClass("NSMenuItem"), "alloc"), "init"), "autorelease");
    tell(item, "setSubmenu:", menu);
    insert(bar, item, at);
}

/* Puts an item into the menu with this title, at this place from the top. Without a title it is a line. */
void botbox_menu_item(const uint8_t *menu_title, size_t menu_length, const uint8_t *title, size_t length,
                      uint32_t key, int32_t shift, int32_t number, int64_t at) {
    id menu = menu_named(text_of(menu_title, menu_length));
    if (!menu || at < 0 || at > number_of(menu, "numberOfItems")) return;
    if (length == 0) {
        insert(menu, ask((id)objc_getClass("NSMenuItem"), "separatorItem"), at);
        return;
    }
    uint8_t sign = (uint8_t)key;
    id item = ((id(*)(id, SEL, id, SEL, id))objc_msgSend)(ask((id)objc_getClass("NSMenuItem"), "alloc"), sel_registerName("initWithTitle:action:keyEquivalent:"),
                                                        text_of(title, length), sel_registerName("sendKeys:"), text_of(&sign, 1));
    ask(item, "autorelease");
    set_number(item, "setKeyEquivalentModifierMask:", COMMAND | (shift ? SHIFT : 0));
    set_number(item, "setTag:", number);
    tell(item, "setTarget:", sender());
    insert(menu, item, at);
    let_keys_pass(menu);
}

void botbox_menu_allow(uint64_t numbers) { allowed = numbers; }

/* A menu whose items can always be clicked. */
static id own_menu(void) {
    id menu = ask(ask((id)objc_getClass("NSMenu"), "alloc"), "init");
    ((void (*)(id, SEL, BOOL))objc_msgSend)(menu, sel_registerName("setAutoenablesItems:"), NO);
    return menu;
}

static void add_item(id menu, const uint8_t *title, size_t length, const char *message, int32_t number) {
    id item = ((id(*)(id, SEL, id, SEL, id))objc_msgSend)(ask((id)objc_getClass("NSMenuItem"), "alloc"), sel_registerName("initWithTitle:action:keyEquivalent:"),
                                                        text_of(title, length), sel_registerName(message), text_of(NULL, 0));
    ask(item, "autorelease");
    set_number(item, "setTag:", number);
    tell(item, "setTarget:", sender());
    insert(menu, item, number_of(menu, "numberOfItems"));
}

/* Adds an item to the menu that botbox_popup shows next. Without a title it is a line. */
void botbox_popup_item(const uint8_t *title, size_t length, int32_t number) {
    if (!popup) popup = own_menu();
    if (length == 0) {
        insert(popup, ask((id)objc_getClass("NSMenuItem"), "separatorItem"), number_of(popup, "numberOfItems"));
        return;
    }
    add_item(popup, title, length, "take:", number);
}

/* Shows the menu at the pointer until the person has taken an item or put it away. The number of the item,
 * or -1. The menu is gone after that. */
int32_t botbox_popup(void) {
    taken = -1;
    if (!popup) return taken;
    Place pointer = ((Place(*)(id, SEL))objc_msgSend)((id)objc_getClass("NSEvent"), sel_registerName("mouseLocation"));
    ((BOOL(*)(id, SEL, id, Place, id))objc_msgSend)(popup, sel_registerName("popUpMenuPositioningItem:atLocation:inView:"), NULL, pointer, NULL);
    ask(popup, "release");
    popup = NULL;
    return taken;
}

/* Begins the menu of the icon in the Dock anew. macOS adds its own items below. */
void botbox_dock_clear(void) {
    id listener = ask(application(), "delegate");
    if (!listener) return;
    class_addMethod(object_getClass(listener), sel_registerName("applicationDockMenu:"), (IMP)dock_menu, "@@:@");
    if (dock) ask(dock, "autorelease");
    dock = own_menu();
}

void botbox_dock_item(const uint8_t *title, size_t length, int32_t number) {
    if (dock) add_item(dock, title, length, "takeDock:", number);
}

/* The number of the item that was taken since the last question, or -1. */
int32_t botbox_dock_taken(void) {
    int32_t number = dock_taken;
    dock_taken = -1;
    return number;
}
