#ifndef CANDY_DRIVER_H
#define CANDY_DRIVER_H

#include <stdint.h>
#include <so_util/so_util.h>

int  candy_init(so_module *mod, const char *data_dir, const char *save_file);
void candy_frame(void);
void candy_shutdown(void);
void candy_key(int32_t keycode, int32_t action);
void candy_touch(int32_t id, int32_t action, int32_t x, int32_t y);
void candy_set_portrait(int on);
int  candy_is_portrait(void);

#endif
