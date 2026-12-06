#include "plugin.h"
#include "lib/configfile.h"
#include "lib/highscore.h"
#include "lib/playback_control.h"

/* ---------- file paths ---------- */
#define CFG_FILE    PLUGIN_GAMES_DATA_DIR "/dotcatcher.cfg"
#define SCORE_FILE  PLUGIN_GAMES_DATA_DIR "/dotcatcher.score"
#define NUM_SCORES  5
#define CFG_VER     1

/* ---------- game state ---------- */
static int player_x, player_y;   /* player centre position */
static int dot_x, dot_y;         /* dot centre position */
static int score;
static bool running;
static struct highscore scores[NUM_SCORES];

/* ---------- config ---------- */
static int speed = 3;             /* 1 (slow) to 10 (fast) */

static struct configdata cfg[] = {
    { TYPE_INT, 1, 10, { .int_p = &speed }, "speed", NULL },
};

/* ---------- helper: place the dot randomly ---------- */
static void spawn_dot(void) {
    dot_x = rb->rand() % (LCD_WIDTH  - 16) + 8;
    dot_y = rb->rand() % (LCD_HEIGHT - 24) + 12;
}

/* ---------- draw everything ---------- */
static void draw(void) {
    rb->lcd_clear_display();

    /* dot — bright red square */
    rb->lcd_set_foreground(LCD_RGBPACK(255, 80, 80));
    rb->lcd_fillrect(dot_x - 4, dot_y - 4, 8, 8);

    /* player — cyan square */
    rb->lcd_set_foreground(LCD_RGBPACK(80, 200, 255));
    rb->lcd_fillrect(player_x - 6, player_y - 6, 12, 12);

    /* HUD text */
    rb->lcd_set_foreground(LCD_WHITE);
    rb->lcd_setfont(FONT_SYSFIXED);
    rb->lcd_putsxyf(0, 0, "Score: %d  Speed: %d", score, speed);

    rb->lcd_update();
}

/* ---------- main game loop ---------- */
static void run_game(void) {
    player_x = LCD_WIDTH  / 2;
    player_y = LCD_HEIGHT / 2;
    score    = 0;
    running  = true;

    rb->srand(*rb->current_tick);
    spawn_dot();

    while (running) {
        /* timeout drives frame rate: slower speed = longer wait = fewer fps */
        long btn = rb->button_get_w_tmo(HZ / (speed * 2 + 2));
        rb->reset_poweroff_timer();

        switch (btn) {
            case BUTTON_LEFT:                    player_x -= 8; break;
            case BUTTON_RIGHT:                   player_x += 8; break;
            case BUTTON_MENU:                    player_y -= 8; break;
            case BUTTON_PLAY:                    player_y += 8; break;
            case BUTTON_SCROLL_FWD:              player_x += 4; break;
            case BUTTON_SCROLL_BACK:             player_x -= 4; break;
            case BUTTON_SELECT | BUTTON_REPEAT:  running = false; break;
            default:
                if (rb->default_event_handler(btn) == SYS_USB_CONNECTED)
                    running = false;
            break;
        }

        /* clamp player inside screen */
        if (player_x < 6)           player_x = 6;
        if (player_x > LCD_WIDTH-6) player_x = LCD_WIDTH - 6;
        if (player_y < 6)           player_y = 6;
        if (player_y > LCD_HEIGHT-6) player_y = LCD_HEIGHT - 6;

        /* collision: catch dot if close enough */
        int dx = player_x - dot_x;
        int dy = player_y - dot_y;
        if (dx < 0) dx = -dx;   /* absolute value without using abs() */
            if (dy < 0) dy = -dy;
            if (dx < 10 && dy < 10) {
                score++;
                rb->beep_play(880 + score * 20, 60, 15000);
                spawn_dot();
            }

            draw();
    }
}

/* ---------- settings sub-menu ---------- */
static void settings_menu(void) {
    int sel = 0;
    bool done = false;

    MENUITEM_STRINGLIST(menu, "Settings", NULL,
                        "Speed",
                        "Playback Control",
                        "Back");

    while (!done) {
        switch (rb->do_menu(&menu, &sel, NULL, false)) {
            case 0:
                rb->set_int("Speed", "", UNIT_INT,
                            &speed, NULL, 1, 1, 10, NULL);
                configfile_save(CFG_FILE, cfg, ARRAYLEN(cfg), CFG_VER);
                break;
            case 1:
                playback_control(NULL);
                break;
            default:
                done = true;
                break;
        }
    }
}

/* ---------- plugin entry point ---------- */
enum plugin_status plugin_start(const void *parameter) {
    (void)parameter;

    /* load saved config and scores */
    configfile_load(CFG_FILE, cfg, ARRAYLEN(cfg), CFG_VER);
    highscore_load(SCORE_FILE, scores, NUM_SCORES);

    int sel = 0;
    bool quit = false;

    MENUITEM_STRINGLIST(main_menu, "Dot Catcher", NULL,
                        "Play",
                        "Settings",
                        "High Scores",
                        "Quit");

    while (!quit) {
        switch (rb->do_menu(&main_menu, &sel, NULL, false)) {
            case 0: {
                /* braces required: C can't jump over a variable declaration */
                run_game();
                int rank = highscore_update(score, 0, "---",
                                            scores, NUM_SCORES);
                highscore_save(SCORE_FILE, scores, NUM_SCORES);
                if (rank >= 0)
                    highscore_show(rank, scores, NUM_SCORES, false);
                break;
            }
            case 1:
                settings_menu();
                break;
            case 2:
                highscore_show(-1, scores, NUM_SCORES, false);
                break;
            default:
                quit = true;
                break;
        }
    }

    return PLUGIN_OK;
}
