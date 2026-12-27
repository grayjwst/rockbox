#include "plugin.h"  // Rockbox API
#include "pluginbitmaps/dino_run_sprite.h"
#include "lib/pluginlib_actions.h"

static const struct button_mapping *plugin_contexts[] = { pla_main_ctx };

#define EXIT PLA_UP
#define JUMP PLA_SELECT
#define CROUCH PLA_DOWN

const int ground_width = 1200;

const int y = LCD_HEIGHT * 3/4;

struct Object
{
    int x;
    int y;

    int frameX;
    int frameY;

    int frameW;
    int frameH;
};

struct Object stars[3] =
{
    { 50,  50, 645,  1, 9, 10 },
    { 250, 75, 645, 10, 9, 10 },
    { 100, 95, 645, 20, 9, 10 }
};

struct Object moon = {
    100, 20, 484, 2, 20, 45
};

struct Object clouds[3] =
{
    { 20,  20, 86, 2, 46, 13 },
    { 180, 95, 86, 2, 46, 13 },
    { 245, 45, 86, 2, 46, 13 }
};

struct Object cactus_small[3] =
{
    { 320 + 30, y-30, 228, 2, 17, 35 },
    { 320 + 140, y-30, 245, 2, 34, 35 },
    { 320 + 80, y-30, 279, 2, 51, 35 }
};

enum plugin_status plugin_start(const void *parameter)
{
    rb->srand(*rb->current_tick);
    (void)parameter;
    bool quit = false;
    int button_action;
    int ground_x = 0;
    int ground_x2 = ground_width;
    int scroll_speed = 5;

    rb->splash(HZ * 2, "Get Ready!");

    while (!quit) { // main loop

        rb->lcd_clear_display(); // init display
        rb->lcd_set_background(LCD_BLACK);
        rb->lcd_set_foreground(LCD_WHITE);

        for (int i = 0; i < 3; i++)
        {
        cactus_small[i].x = cactus_small[i].x - scroll_speed;
        }

        ground_x = ground_x - scroll_speed; // ground math
        ground_x2 = ground_x2 - scroll_speed;

        if (ground_x <= -ground_width)
        {
            ground_x = ground_x2 + ground_width;
        }

        if (ground_x2 <= -ground_width)
        {
            ground_x2 = ground_x + ground_width;
        }

        rb->lcd_bitmap_transparent_part( // draw ground
            dino_run_sprite,
            2,
            54,
            BMPWIDTH_dino_run_sprite,
            ground_x,
            y,
            ground_width,
            10
        );

        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            2,
            54,
            BMPWIDTH_dino_run_sprite,
            ground_x2,
            y,
            ground_width,
            10
        );

        rb->lcd_bitmap_transparent_part( // draw moon
            dino_run_sprite,
            moon.frameX,
            moon.frameY,
            BMPWIDTH_dino_run_sprite,
            moon.x,
            moon.y,
            moon.frameW,
            moon.frameH
        );

        for (int i = 0; i < 3; i++) // draw stuff
        {
            rb->lcd_bitmap_transparent_part(
                dino_run_sprite,
                stars[i].frameX,
                stars[i].frameY,
                BMPWIDTH_dino_run_sprite,
                stars[i].x,
                stars[i].y,
                stars[i].frameW,
                stars[i].frameH
            );
            rb->lcd_bitmap_transparent_part(
                dino_run_sprite,
                clouds[i].frameX,
                clouds[i].frameY,
                BMPWIDTH_dino_run_sprite,
                clouds[i].x,
                clouds[i].y,
                clouds[i].frameW,
                clouds[i].frameH
            );
            rb->lcd_bitmap_transparent_part(
                dino_run_sprite,
                cactus_small[i].frameX,
                cactus_small[i].frameY,
                BMPWIDTH_dino_run_sprite,
                cactus_small[i].x,
                cactus_small[i].y,
                cactus_small[i].frameW,
                cactus_small[i].frameH
            );

        }

        rb->lcd_update();
        button_action = pluginlib_getaction(HZ/30, plugin_contexts,
                                            ARRAYLEN(plugin_contexts));
        if (button_action == EXIT) {
            quit = true;
        }

    } // closes while (!quit)

    return PLUGIN_OK;
} // closes plugin_start
