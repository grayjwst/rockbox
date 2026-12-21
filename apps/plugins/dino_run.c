#include "plugin.h"  // Rockbox API
#include "pluginbitmaps/dino_run_sprite.h"
#include "lib/pluginlib_actions.h"

static const struct button_mapping *plugin_contexts[] = { pla_main_ctx };

#define EXIT PLA_UP
#define JUMP PLA_SELECT
#define CROUCH PLA_DOWN

static bool check_collision(
    int ax, int ay, int aw, int ah,
    int bx, int by, int bw, int bh)
{
    if (ax < bx + bw &&
        ax + aw > bx &&
        ay < by + bh &&
        ay + ah > by)
    {
        return true;
    }

    return false;
}

static bool crashed(void){
    if (check_collision(dino_hitbox_X, currentDinoY, dino_hitbox_W, dino_hitbox_H,
        cactus_hitbox_X, cactus_hitbox_Y, cactus_hitbox_W, cactus_hitbox_H)) {
        return true;
        }
    return false;
}

enum plugin_status plugin_start(const void *parameter)
{
    (void)parameter; // ignore warnings

    bool quit = false;
    int button_action;

    rb->splash(HZ * 2, "Get Ready!");
    rb->srand(*rb->current_tick); // init randomizer

    int y = LCD_HEIGHT * 3/4;

    int moving_item_speed = 8;

    //ground
    int groundX1 = 0;
    int groundY = y;
    int ground_frame_x = 2;
    int ground_frame_y = 54;
    int ground_frame_w = 1200;
    int ground_frame_h = 10;
    int groundX2 = ground_frame_w;

    //moon
    int moonX = 100;
    int moonY = 20;
    int moon_frame_x = 484;
    int moon_frame_y = 2;
    int moon_frame_w = 20;
    int moon_frame_h = 45;

    //stars
    int star1X = 50;
    int star2X = 250;
    int star3X = 100;
    int star1Y = 50;
    int star2Y = 75;
    int star3Y = 95;
    int star_frame_x = 645;
    int star1_frame_y = 1;
    int star2_frame_y = 10;
    int star3_frame_y = 20;
    int star_frame_w = 9;
    int star_frame_h = 10;

    //clouds
    int cloud1X = 20;
    int cloud2X = 180;
    int cloud3X = 245;

    int cloud1Y = 20;
    int cloud2Y = 95;
    int cloud3Y = 45;

    int cloud_frame_x = 86;
    int cloud_frame_y = 2;
    int cloud_frame_w = 46;
    int cloud_frame_h = 13;

    // dino
    int dinoX = 8;
    int dinoY = y - 35;
    int dino_frame_Y = 2;
    int dino_frame_W = 44;
    int dino_frame_H = 48;

    //dino step 1
    int dino_step_1_frame_X = 936;

    //dino step 2
    int dino_step_2_frame_X = 980;

    //dino jump
    int dino_jump_frame_X = 848;
    //dino stuck
    int dino_stuck_frame_X = 1024;

    // cactus
    int cactusY = y - 30;
    int cactusX = 320;
    // small cactus
    int small_cactus_frame_X = 228;
    int small_cactus_frame_Y = 2;
    int small_cactus_frame_W = 17;
    int small_cactus_frame_H = 35;

    int small_cactus_2_frame_X = 245;
    int small_cactus_2_frame_Y = 2;
    int small_cactus_2_frame_W = 34;
    int small_cactus_2_frame_H = 35;

    int small_cactus_3_frame_X = 279;
    int small_cactus_3_frame_Y = 2;
    int small_cactus_3_frame_W = 51;
    int small_cactus_3_frame_H = 35;
    // big cactus
    int big_cactus_frame_X = 332;
    int big_cactus_frame_Y = 2;
    int big_cactus_frame_W = 25;
    int big_cactus_frame_H = 50;

    int big_cactus_2_frame_X = 357;
    int big_cactus_2_frame_Y = 2;
    int big_cactus_2_frame_W = 50;
    int big_cactus_2_frame_H = 50;

    int big_cactus_4_frame_X = 279;
    int big_cactus_4_frame_Y = 2;
    int big_cactus_4_frame_W = 75;
    int big_cactus_4_frame_H = 35;

    // jump variables
    bool is_jumping = false;
    int jump_height = 0;
    int jump_velocity = 0;
    int jump_strength = 15;
    int gravity = 5;

    while (!quit) { // main loop

        button_action = pluginlib_getaction(HZ/30, plugin_contexts,
                                            ARRAYLEN(plugin_contexts));

        rb->lcd_clear_display();  // init display
        rb->lcd_set_background(LCD_BLACK);
        rb->lcd_set_foreground(LCD_WHITE);

        //draw ground
        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            ground_frame_x,
            ground_frame_y,
            BMPWIDTH_dino_run_sprite,
            groundX1,
            groundY,
            ground_frame_w,
            ground_frame_h
        );

        // Draw second ground image
        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            ground_frame_x,
            ground_frame_y,
            BMPWIDTH_dino_run_sprite,
            groundX2,
            groundY,
            ground_frame_w,
            ground_frame_h
        );

        // move the ground
        groundX1 -= moving_item_speed;
        groundX2 -= moving_item_speed;
        if (groundX1 < -ground_frame_w) {
            groundX1 = groundX2 + ground_frame_w;
        }

        if (groundX2 <= -ground_frame_w) {
            groundX2 = groundX1 + ground_frame_w;
        }

        // draw moon
        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            moon_frame_x,
            moon_frame_y,
            BMPWIDTH_dino_run_sprite,
            moonX,
            moonY,
            moon_frame_w,
            moon_frame_h
        );

        //place the stars
        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            star_frame_x,
            star1_frame_y,
            BMPWIDTH_dino_run_sprite,
            star1X,
            star1Y,
            star_frame_w,
            star_frame_h
        );

        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            star_frame_x,
            star2_frame_y,
            BMPWIDTH_dino_run_sprite,
            star2X,
            star2Y,
            star_frame_w,
            star_frame_h
        );

        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            star_frame_x,
            star3_frame_y,
            BMPWIDTH_dino_run_sprite,
            star3X,
            star3Y,
            star_frame_w,
            star_frame_h
        );

        // draw clouds
        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            cloud_frame_x,
            cloud_frame_y,
            BMPWIDTH_dino_run_sprite,
            cloud1X,
            cloud1Y,
            cloud_frame_w,
            cloud_frame_h
        );

        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            cloud_frame_x,
            cloud_frame_y,
            BMPWIDTH_dino_run_sprite,
            cloud2X,
            cloud2Y,
            cloud_frame_w,
            cloud_frame_h
        );

        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            cloud_frame_x,
            cloud_frame_y,
            BMPWIDTH_dino_run_sprite,
            cloud3X,
            cloud3Y,
            cloud_frame_w,
            cloud_frame_h
        );

        // small cactus
        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            small_cactus_frame_X,
            small_cactus_frame_Y,
            BMPWIDTH_dino_run_sprite,
            cactusX,
            cactusY,
            small_cactus_frame_W,
            small_cactus_frame_H
        );

        //small cactus 2
        rb->lcd_bitmap_transparent_part(
            dino_run_sprite,
            small_cactus_2_frame_X,
            small_cactus_2_frame_Y,
            BMPWIDTH_dino_run_sprite,
            cactusX + 75,
            cactusY,
            small_cactus_2_frame_W,
            small_cactus_2_frame_H
        );

        // update cactus position
        cactusX -= moving_item_speed;
        if (cactusX < -small_cactus_frame_W) {
            cactusX = LCD_WIDTH + (rb->rand() % 81);
        }

        // dino hitbox
        int dino_hitbox_W = dino_frame_W - 10;
        int dino_hitbox_H = dino_frame_H - 5;
        int dino_hitbox_X = dinoX + 5;

        // cactus hitbox
        int cactus_hitbox_W = small_cactus_frame_W - 5;
        int cactus_hitbox_H = small_cactus_frame_H;
        int cactus_hitbox_X = cactusX + 10;
        int cactus_hitbox_Y = cactusY;

        int cactus2_hitbox_X = cactusX + 75 + 2;
        int cactus2_hitbox_W = small_cactus_2_frame_W - 4;

        // Calculate dinosaur's current position
        int currentDinoY = dinoY - jump_height;

        // Check collision
        if (crashed()) {
            rb->lcd_bitmap_transparent_part(
                dino_run_sprite,
                dino_stuck_frame_X,
                dino_frame_Y,
                BMPWIDTH_dino_run_sprite,
                dinoX,
                currentDinoY,
                dino_frame_W,
                dino_frame_H
            );
            rb->lcd_update();
            rb->splash(HZ * 2, "Game Over!");
            return PLUGIN_OK;
        }

        // Start a jump
        if (button_action == JUMP && !is_jumping) {
            is_jumping = true;
            jump_velocity = jump_strength;
            rb->beep_play(519, 138, 30000);
        }

        // Update jump physics
        if (is_jumping) {
            jump_height += jump_velocity;
            jump_velocity -= gravity;

            if (jump_height <= 0) {
                jump_height = 0;
                jump_velocity = 0;
                is_jumping = false;
            }
        }

        // draw jumping dino
        if (is_jumping) {
            rb->lcd_bitmap_transparent_part(
                dino_run_sprite,
                dino_jump_frame_X,
                dino_frame_Y,
                BMPWIDTH_dino_run_sprite,
                dinoX,
                currentDinoY,
                dino_frame_W,
                dino_frame_H
            );

        } else {
            // draw walking dino
            if ((*rb->current_tick / 10) % 2 == 0) {
                // dino first step
                rb->lcd_bitmap_transparent_part(
                    dino_run_sprite,
                    dino_step_1_frame_X,
                    dino_frame_Y,
                    BMPWIDTH_dino_run_sprite,
                    dinoX,
                    dinoY,
                    dino_frame_W,
                    dino_frame_H
                );

            } else {
                // dino second step
                rb->lcd_bitmap_transparent_part(
                    dino_run_sprite,
                    dino_step_2_frame_X,
                    dino_frame_Y,
                    BMPWIDTH_dino_run_sprite,
                    dinoX,
                    dinoY,
                    dino_frame_W,
                    dino_frame_H
                );
            }
        }

         // draw hitboxes
        rb->lcd_drawrect(
            dinoX,
            currentDinoY,
            dino_hitbox_W,
            dino_hitbox_H
        );

        rb->lcd_drawrect(
            cactus_hitbox_X,
            cactus_hitbox_Y,
            cactus_hitbox_W,
            cactus_hitbox_H
        );

        if (button_action == EXIT) {
            quit = true;
        }

    rb->lcd_update();

    } // closes while (!quit)

    return PLUGIN_OK;
} // closes plugin_start
