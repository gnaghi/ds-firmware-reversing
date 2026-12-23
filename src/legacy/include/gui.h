/*
 * gui.h - ARM9 GUI firmware main structures and declarations
 */

#ifndef GUI_H
#define GUI_H

#include <stddef.h>
#include "nds_hw.h"
#include "fw_settings.h"

/* Screen state IDs */
#define SCREEN_NONE            0
#define SCREEN_MAIN_MENU       1
#define SCREEN_SETTINGS_LIST   2
/* 3 is unused */
#define SCREEN_LANGUAGE        4
#define SCREEN_THEME_SELECT    5
#define SCREEN_TOUCH_CALIB     6
#define SCREEN_NICKNAME        7
#define SCREEN_MESSAGE         8
#define SCREEN_ALARM           9
#define SCREEN_ALARM_DISPLAY   10
#define SCREEN_CLOCK           11
#define SCREEN_BIRTHDAY        12
#define SCREEN_GBA_SCREEN      13
#define SCREEN_BOOT_SPLASH     14
#define SCREEN_POWER_OFF       15

#define SCREEN_COUNT           16

/* State machine phases */
#define PHASE_READY            0
#define PHASE_RUNNING          1
#define PHASE_EXIT_CHECK       2
#define PHASE_TEARDOWN         3

/* GUI state context (3 words on stack in gui_main) */
typedef struct {
    int current_screen;     /* active screen ID */
    int next_screen;        /* requested transition (0 = none) */
    int phase;              /* lifecycle phase */
} GuiState;

/* Screen callbacks */
typedef void (*ScreenInitFn)(void);
typedef int  (*ScreenUpdateFn)(void);
typedef int  (*ScreenGetNextFn)(void);
typedef int  (*ScreenTeardownFn)(void);

typedef struct {
    ScreenInitFn     init;
    ScreenUpdateFn   update;
    ScreenGetNextFn  get_next;
    ScreenTeardownFn teardown;
} ScreenCallbacks;

/* ---- Runtime library functions (provided by arm9boot at 0x01FCxxxx) ---- */
/* These are resolved at runtime, not linked statically.                     */
/* For compilation, they are declared as weak/extern stubs.                  */

/* Core system */
void* bios_get_sysinfo(void);                      /* 0x01FCCC14 */
void  bios_vblank_wait(void);                      /* 0x01FCB360 */
void  bios_irq_disable(void);                      /* 0x01FD3930 */
void  bios_irq_enable(void);                       /* 0x01FD3944 */

/* Display / resources */
void  bios_load_bg(int bg_id, int engine);         /* 0x01FCC900 */
void  bios_load_cell_screen(int id, int engine);   /* 0x01FCC540 */
void* bios_get_sprite_system(void);                /* 0x01FCC108 */
void* bios_get_sprite_sys(void);                   /* alias */
void  bios_create_sprite(void *sys, void *oam, void *res, int cell_id);
void  bios_hw_init_display(int a, int b);          /* 0x01FD2664 */
void  bios_setup_sub_disp(void);                   /* 0x01FCC84C */
void  bios_setup_sub_disp2(void);                  /* 0x01FCC804 */
void  bios_setup_main_disp(void);                  /* 0x01FCC7E0 */
void  bios_clear_screen(void);                     /* 0x01FCC828 */
void  bios_disable_blend(void);                    /* 0x01FCC798 */
void  bios_hide_sprites(void);                     /* 0x01FCC78C */
void  bios_disable_all_bg(void);                   /* 0x01FCB55C */
void  bios_enable_touch(void);                     /* 0x01FCB710 */
void  bios_dma_setup(int reg, int a, int b, int c, int d);
void  bios_dma_copy_vram(void *a, int b, void *c); /* 0x01FD4DFC */
void* bios_get_resource(void);                     /* 0x01FCB318 */
void  bios_init_bg_system(void);                   /* 0x01FCB4F0 */
void  bios_setup_bg_data(void *a, void *b);        /* 0x01FCB45C */
void  bios_load_pal_set(int addr);                 /* 0x01FCB8B8 */
void* bios_load_gui_data(void *ptr);               /* 0x01FD0630 */
void  bios_clear_cells(void);                      /* 0x01FCC6E8 */
void  bios_setup_cell_sys(void *a, void *b);       /* 0x01FCC0C8 */
void  bios_init_cell_anims(void *a);               /* 0x01FCCAA0 */
void  bios_reset_cell_sys(void *a);                /* 0x01FCC698 */
void  bios_update_sprites(void);                   /* 0x01FCC9DC */
void  bios_render_sprites(void);                   /* 0x01FCC598 */
void  bios_process_cells(void);                    /* 0x01FCC924 */
void  bios_update_cells(void);                     /* 0x01FCC414 */

/* Audio */
void  bios_play_sfx(int sfx_id);                   /* 0x01FCABC0 */

/* Input */
int   bios_check_touch(void);                      /* 0x01FCC4F8 */
int   bios_get_touch_state(void);                  /* 0x01FCB5B0 */
int   bios_get_touch_x(void);                      /* 0x01FCB5A4 */
int   bios_get_touch_y(void);                      /* 0x01FCB598 */
int   bios_check_button(int key);                  /* 0x01FCB5E8 */
int   bios_check_dpad(int a, int b);               /* 0x01FCB754 */
int   bios_check_dpad2(int a, int b);              /* 0x01FCB7D4 */
int   bios_check_select_btn(int a);                /* 0x01FCB798 */
int   bios_check_timer(int a);                     /* 0x01FCB5D8 */
void  bios_update_input(int a, int b);             /* 0x01FCB80C */
int   bios_touch_hit_test(void *tbl, int x, int y);/* 0x01FD0664 */

/* Animation */
int   bios_check_anim_done(void *obj, int param);  /* 0x01FCB7F8 */
int   bios_check_transition(int id);               /* 0x01FCC890 */
void  bios_set_fade_level(int level);              /* 0x01FC9EA8 */
void  bios_set_brightness(int a, int b, int c);    /* 0x01FCCAEC */
int   bios_div(int a, int b);                      /* 0x01FD41AC */

/* Memory / DMA */
void  bios_dma_copy16(void *src, int dest_off, int size);
void  bios_dma_copy32(void *src, int dest_off, int size);
void  bios_dma_flush(void *addr, int size);        /* 0x01FD3078 */
void  bios_memset_struct(int val, void *dest, int size);
void  bios_memset16(int val, void *dest, int size);/* 0x01FD528C */
void  bios_memset32(void *dest, int val, int size);/* 0x01FD5194 */
void  bios_memcpy(int size, void *dest);           /* 0x01FD5388 */
void  bios_copy_pal_data(void *dst, void *src, int sz);

/* Firmware SPI */
void  bios_fw_save(void *settings_base);           /* 0x01FCF828 */
void  bios_init_touch_cal(void *buf, ...);         /* 0x01FD6058 (varargs) */
void  bios_apply_touch_cal(void *buf);             /* 0x01FD62A0 */
void  bios_init_touch(void);                       /* 0x01FCB568 */

/* Clock / RTC */
void  bios_read_time(void *buf);                   /* 0x01FCDF0C */
void  bios_init_rtc(void);                         /* 0x01FCBAA4 */
void  bios_set_rtc_mode(int mode);                 /* 0x01FCBA40 */
void  bios_init_alarm(void *ptr);                  /* 0x01FCDF28 */
int   bios_days_in_month(int a, int month, int b); /* 0x01FCDFEC */
void  bios_setup_alarm_disp(void *a, int b, int c);/* 0x01FCD530 */

/* DS Phat specific */
void  bios_ds_phat_display(void);                  /* 0x01FCC880 */
void  bios_ds_phat_init(void);                     /* 0x01FC9EF4 */
void  bios_ds_phat_per_frame(void);                /* 0x01FC9E24 */

/* Rendering */
void  bios_clear_vram_main(void *a, int b, int c); /* 0x01FD4E24 */
void  bios_clear_vram_sub(void *a, int b, int c);  /* 0x01FD4F64 */

/* ---- GUI functions ---- */

void gui_main(void);
void gui_state_dispatch(GuiState *state);
void gui_hw_init(void);
void gui_post_init(void);
void gui_pre_dispatch(void);
void gui_state_common_init(void);
void gui_state_common_update(void);
void gui_state_common_exit(void);
void gui_state_common_teardown(void);

void clear_sprite_slots(void);
void apply_touch_calibration(void);

/* Animation system */
void anim_step(void);
int  anim_get_value(void);
void anim_reset(void *anim);
void anim_advance_frame(void *anim);
int  anim_is_at_target(void *anim);
int  touch_in_bounds(int x, int y);

/* Event queue */
int  queue_event(int event_id);
int  event_queue_peek(void);
int  event_queue_dequeue(void);
void event_queue_reset(void);

/* Palette animation */
void palette_anim_update(int context);
void palette_blend_step(int context);
void color_lerp_step(int context);

/* Text/tile rendering */
void *tilemap_flush(void);
void *get_tile_buffer(void);
void draw_tile_rect(int tm, int entry, int fill, int x1, int y1, int x2, int y2);
void font_load_and_decompress(void);

/* Keyboard */
void keyboard_build_tilemap(void *dest, int palette, int base_tile);
void keyboard_set_cursor_pos(int x, int y, int visible);
void keyboard_init_layout(int page);
int  keyboard_get_state(void);
void keyboard_render(void);
void keyboard_handle_cursor_blink(void);
void keyboard_handle_page_switch(void);

/* Menu helpers */
int  menu_slide_in_anim(void *items);
int  menu_fade_in_anim(void *items);
int  menu_fade_out_anim(void *items);
void menu_render_items(void *render_ctx, void *items, void *selected);
void menu_update_sprites(void *items);
void menu_update_scroll(void *items);

/* Theme helpers */
int  theme_blend_anim_step(void);
int  theme_scroll_decel(void);
int  theme_palette_cycle_anim(void);
void theme_handle_input(void);
int  theme_confirm_save(void);
void theme_render_preview(void);
void theme_update_display(void);

/* Nickname/Message helpers */
void nickname_handle_char_input(void);
void nickname_handle_backspace(void);
void nickname_update_display(void);
void nickname_render_text(void);

/* Shared fade helpers */
int  birthday_fade_in(void *ctx);
int  birthday_fade_out(void *ctx);
void birthday_render(void);
int  check_input_or_touch(int btn1, int btn2, int touch);
int  handle_touch_input(int btn1, int btn2, int touch);

/* DS Lite */
void dslite_per_frame_handler(void);
void dslite_set_backlight(int level);
void dslite_brightness_update(int max);
void dslite_settings_factory_reset(void);

/* Rendering pipeline */
void master_screen_resource_loader(int *param);
int  util_div_round(void);

/* Heap */
void *heap_alloc(int size);
void  heap_free(void *ptr);
void *mem_copy(void *dest, void *src, int size);

/* Screen implementations */
void screen1_main_menu_init(void);
int  screen1_main_menu_update(void);
int  screen1_main_menu_get_next(void);
int  screen1_main_menu_teardown(void);

/* ... (other screens follow same pattern) ... */

#endif /* GUI_H */
