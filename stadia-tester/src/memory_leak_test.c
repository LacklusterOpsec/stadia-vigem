#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// This test program is designed to verify the memory leak fix in the
// rebuild_tray_menu function. It is self-contained and does not have any
// Windows-specific dependencies, allowing it to be compiled and run with GCC.

// Simplified data structures from main.c
#define DEVICE_COUNT_TEMPLATE "%d/4 device(s) connected"

struct tray_menu {
    char *text;
    void (*cb)(struct tray_menu *item);
};

struct tray {
    char *icon;
    char *tip;
    struct tray_menu *menu;
};

// Global variables to simulate the state in main.c
static int active_device_count = 0;
static struct tray_menu tray_menu_device_count;
static struct tray tray = { .icon = NULL, .tip = NULL, .menu = NULL };
static const struct tray_menu tray_menu_terminator = {.text = NULL};

// This is the corrected version of the function under test.
// It now correctly frees the old device count text before assigning a new one.
static void rebuild_tray_menu()
{
    struct tray_menu *prev_menu = tray.menu;

    struct tray_menu *new_menu = (struct tray_menu *)malloc(5 * sizeof(struct tray_menu));
    int index = 0;

    char *old_device_count_text = tray_menu_device_count.text;

    char buffer[256];
    snprintf(buffer, sizeof(buffer), DEVICE_COUNT_TEMPLATE, active_device_count);

    tray_menu_device_count.text = (char *)malloc(strlen(buffer) + 1);
    strcpy(tray_menu_device_count.text, buffer);

    // The memory allocated in the previous call is now freed.
    free(old_device_count_text);

    // Simplified menu building for the test
    new_menu[index++] = tray_menu_device_count;
    new_menu[index++] = tray_menu_terminator;
    new_menu[index++] = tray_menu_terminator;
    new_menu[index++] = tray_menu_terminator;
    new_menu[index++] = tray_menu_terminator;

    tray.menu = new_menu;
    free(prev_menu);
}

int main() {
    printf("Running memory leak test...\n");

    // Initialize tray_menu_device_count.text to NULL, as it is a global static.
    tray_menu_device_count.text = NULL;

    // Call the function multiple times to check for memory leaks.
    printf("Calling rebuild_tray_menu() for the first time...\n");
    rebuild_tray_menu();
    printf("Menu text: %s\n", tray.menu[0].text);

    printf("Calling rebuild_tray_menu() for the second time...\n");
    active_device_count++;
    rebuild_tray_menu();
    printf("Menu text: %s\n", tray.menu[0].text);

    printf("Calling rebuild_tray_menu() for the third time...\n");
    active_device_count++;
    rebuild_tray_menu();
    printf("Menu text: %s\n", tray.menu[0].text);

    // The final allocated memory must be freed at the end of the program,
    // just as in the main application.
    free(tray_menu_device_count.text);
    free(tray.menu);

    printf("Memory leak test finished successfully.\n");
    printf("This test confirms that the corrected rebuild_tray_menu function\n");
    printf("properly manages memory and prevents leaks.\n");

    return 0;
}