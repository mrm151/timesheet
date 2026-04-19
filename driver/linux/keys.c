/*
 * hello-1.c - The simplest kernel module.
 */

#include <linux/module.h> /* Needed by all modules */
#include <linux/moduleparam.h>
#include <linux/printk.h> /* Needed for pr_info() */
#include <linux/init.h>
#include <linux/keyboard.h>
#include <linux/input.h>
#include <linux/uinput.h>
#include <linux/fs.h>

// create a character device/
// this shows up in /proc/So
// register_chrdev(majordevicenumber_to_register [0 = search for free device number], file_operations struct)
// should look at the api for this
// if character device is smaller, then has failed to allocate




/* Our keymap contains 119 entries, so make it a little larger */
#define HELD_KEY_BUFFER_SIZE 128

typedef struct keyboard_notifier_param keypress_ctx_t;

typedef enum {
	KEY_STATE_RELEASED = 0,
	KEY_STATE_PRESSED,
	KEY_STATE_HELD
} key_state_t;

typedef struct key_pressed {
	int keycode;
	key_state_t state;
} key_pressed_t;

static const char *us_keymap[][2] = {
	{"\0", "\0"}, {"_ESC_", "_ESC_"}, {"1", "!"}, {"2", "@"},                       // 0-3
	{"3", "#"}, {"4", "$"}, {"5", "%"}, {"6", "^"},                                 // 4-7
	{"7", "&"}, {"8", "*"}, {"9", "("}, {"0", ")"},                                 // 8-11
	{"-", "_"}, {"=", "+"}, {"_BACKSPACE_", "_BACKSPACE_"},                         // 12-14
	{"_TAB_", "_TAB_"}, {"q", "Q"}, {"w", "W"}, {"e", "E"}, {"r", "R"},             // 15-19
	{"t", "T"}, {"y", "Y"}, {"u", "U"}, {"i", "I"},                                 // 20-23
	{"o", "O"}, {"p", "P"}, {"[", "{"}, {"]", "}"},                                 // 24-27
	{"\n", "\n"}, {"_LCTRL_", "_LCTRL_"}, {"a", "A"}, {"s", "S"},                   // 28-31
	{"d", "D"}, {"f", "F"}, {"g", "G"}, {"h", "H"},                                 // 32-35
	{"j", "J"}, {"k", "K"}, {"l", "L"}, {";", ":"},                                 // 36-39
	{"'", "\""}, {"`", "~"}, {"_LSHIFT_", "_LSHIFT_"}, {"\\", "|"},                 // 40-43
	{"z", "Z"}, {"x", "X"}, {"c", "C"}, {"v", "V"},                                 // 44-47
	{"b", "B"}, {"n", "N"}, {"m", "M"}, {",", "<"},                                 // 48-51
	{".", ">"}, {"/", "?"}, {"_RSHIFT_", "_RSHIFT_"}, {"_PRTSCR_", "_KPD*_"},       // 52-55
	{"_LALT_", "_LALT_"}, {" ", " "}, {"_CAPS_", "_CAPS_"}, {"F1", "F1"},           // 56-59
	{"F2", "F2"}, {"F3", "F3"}, {"F4", "F4"}, {"F5", "F5"},                         // 60-63
	{"F6", "F6"}, {"F7", "F7"}, {"F8", "F8"}, {"F9", "F9"},                         // 64-67
	{"F10", "F10"}, {"_NUM_", "_NUM_"}, {"_SCROLL_", "_SCROLL_"},                   // 68-70
	{"_KPD7_", "_HOME_"}, {"_KPD8_", "_UP_"}, {"_KPD9_", "_PGUP_"},                 // 71-73
	{"-", "-"}, {"_KPD4_", "_LEFT_"}, {"_KPD5_", "_KPD5_"},                         // 74-76
	{"_KPD6_", "_RIGHT_"}, {"+", "+"}, {"_KPD1_", "_END_"},                         // 77-79
	{"_KPD2_", "_DOWN_"}, {"_KPD3_", "_PGDN"}, {"_KPD0_", "_INS_"},                 // 80-82
	{"_KPD._", "_DEL_"}, {"_SYSRQ_", "_SYSRQ_"}, {"\0", "\0"},                      // 83-85
	{"\0", "\0"}, {"F11", "F11"}, {"F12", "F12"}, {"\0", "\0"},                     // 86-89
	{"\0", "\0"}, {"\0", "\0"}, {"\0", "\0"}, {"\0", "\0"}, {"\0", "\0"},           // 90-94
	{"\0", "\0"}, {"_KPENTER_", "_KPENTER_"}, {"_RCTRL_", "_RCTRL_"}, {"/", "/"},   // 95-98
	{"_PRTSCR_", "_PRTSCR_"}, {"_RALT_", "_RALT_"}, {"\0", "\0"},                   // 99-101
	{"_HOME_", "_HOME_"}, {"_UP_", "_UP_"}, {"_PGUP_", "_PGUP_"},                   // 102-104
	{"_LEFT_", "_LEFT_"}, {"_RIGHT_", "_RIGHT_"}, {"_END_", "_END_"},               // 105-17
	{"_DOWN_", "_DOWN_"}, {"_PGDN", "_PGDN"}, {"_INS_", "_INS_"},                   // 108-110
	{"_DEL_", "_DEL_"}, {"\0", "\0"}, {"\0", "\0"}, {"\0", "\0"},                   // 111-114
	{"\0", "\0"}, {"\0", "\0"}, {"\0", "\0"}, {"\0", "\0"},                         // 115-118
	{"_PAUSE_", "_PAUSE_"},                                                         // 119
};


static void key_held(void)
{

}


static void key_pressed(void)
{

}

static void key_released(void)
{
	return;
}


static int keypress_cb(struct notifier_block* block, unsigned long code, void* args)
{
    // Process a key interrupt.
	// On interrupt, the key is in one of three states:
	//	- released
	//	- pressed
	//	- held
	// This application doesn't (shouldn't) know what to do with
	// these states.
	// We just want to relay what has happened to userspace.
	// This function creates an event file under /dev and uploads
	// events to it, e.g "<STATE>_<KEY>\n\0"

	key_pressed_t key_buffer[HELD_KEY_BUFFER_SIZE] = {0};
	static int index = 0;
	keypress_ctx_t *ctx = (keypress_ctx_t*)args;

	// The USB standard for HID keyboards specifies KEY_RESERVED and KEY_MAX.
	// We could probably use a value lower than KEY_MAX as our keymap is smaller
    if (ctx->value > KEY_RESERVED && ctx->value < KEY_MAX)
	{
		// This is the state of the key on interrupt
		key_state_t state = (key_state_t)ctx->down;

		const char *key = us_keymap[ctx->value][0]; // Key as a string

		bool clear_buffer = false;

		switch (state)
		{
			case KEY_STATE_RELEASED:
				/* The key combination has either timed out or completed.
				   We don't care which - send an event with the key combination
				   anyway.
				*/

				if (key == 0)
				{
					return NOTIFY_STOP;
				}

				pr_info("Released key %s\n", key);

				for (int i = 0; i < index; ++i)
				{
					pr_info("key_buffer[%d] = %s\n", i, us_keymap[key_buffer[i].keycode][0]);
					if (ctx->value == key_buffer[i].keycode)
					{
						clear_buffer = true;
						// TODO: Log an event in a file
					}
				}

				if (clear_buffer)
				{
					memset(key_buffer, 0, HELD_KEY_BUFFER_SIZE);
					clear_buffer = false;
					pr_info("Key combination cleared\n");
				}

				// Reset the buffer index
				index = 0;
				return NOTIFY_OK;

			case KEY_STATE_PRESSED:

				key_pressed_t insert = {
					.keycode = ctx->value,
					.state = KEY_STATE_PRESSED
				};

				key_buffer[index++] = insert;
				pr_info("key pressed: %s\n", key);
				return NOTIFY_STOP;

			case KEY_STATE_HELD:
				pr_info("key held: %s\n", key);
				bool pressTurnedHold = false;

				for (int i = 0; i < index; ++i)
				{
					if (ctx->value == key_buffer[i].keycode)
					{
						key_buffer[i].state = KEY_STATE_HELD;
						pressTurnedHold = true;
					}
				}

				return NOTIFY_OK;

			default:
				return NOTIFY_STOP;
		}
	}

    return NOTIFY_OK;
}

static struct notifier_block key_interrupt_block = {
    .notifier_call = keypress_cb,
};

static int __init init_keyboard(void)
{
    pr_info("**************************    Starting key capture    **************************\n");

    /* Register the keyboard interrupt */
	register_keyboard_notifier(&key_interrupt_block);

    /* A nonzero return means init_module failed; module can't be loaded. */
    return 0;
}



static void __exit exit_keyboard(void)
{
    pr_info("Key capture finished.");

    unregister_keyboard_notifier(&key_interrupt_block);
}


module_init(init_keyboard);
module_exit(exit_keyboard);
MODULE_LICENSE("GPL");