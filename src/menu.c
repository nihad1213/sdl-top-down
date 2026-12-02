#include "game.menu.h"
#include "config.h"

#include <string.h>

void menu_init(Menu *menu) {
    memset(menu, 0, sizeof(*menu));
    menu->play_button = (SDL_FRect){ LOGICAL_W / 2.0f - 80, 170, 160, 36 };
    menu->quit_button = (SDL_FRect){ LOGICAL_W / 2.0f - 80, 220, 160, 36 };
}

MenuAction menu_handle_event(Menu *menu, const SDL_Event *event) {
    if (event->type == SDL_EVENT_MOUSE_MOTION) {
        menu->mouse_x = event->motion.x;
        menu->mouse_y = event->motion.y;
    }

    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN && event->button.button == SDL_BUTTON_LEFT) {
        SDL_FPoint p = { event->button.x, event->button.y };
        if (SDL_PointInRectFloat(&p, &menu->play_button)) return MENU_ACTION_PLAY;
        if (SDL_PointInRectFloat(&p, &menu->quit_button)) return MENU_ACTION_QUIT;
    }

    if (event->type == SDL_EVENT_KEY_DOWN && event->key.key == SDLK_RETURN) {
        return MENU_ACTION_PLAY;
    }
    return MENU_ACTION_NONE;
}

static void draw_text_centered(SDL_Renderer *r, const char *s, float cx, float y, float scale) {
    float w = (float)SDL_strlen(s) * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * scale;
    SDL_SetRenderScale(r, scale, scale);
    SDL_RenderDebugText(r, (cx - w / 2) / scale, y / scale, s);
    SDL_SetRenderScale(r, 1.0f, 1.0f);
}

static void draw_button(SDL_Renderer *r, const SDL_FRect *rect, const char *label, bool hover) {
    SDL_SetRenderDrawColor(r, hover ? 120 : 60, hover ? 40 : 30, 30, 255);
    SDL_RenderFillRect(r, rect);
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_RenderRect(r, rect);
    draw_text_centered(r, label, rect->x + rect->w / 2, rect->y + 12, 1.5f);
}

void menu_draw(const Menu *menu, SDL_Renderer *renderer) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
    SDL_FRect full = { 0, 0, LOGICAL_W, LOGICAL_H };
    SDL_RenderFillRect(renderer, &full);

    SDL_SetRenderDrawColor(renderer, 200, 30, 30, 255);
    draw_text_centered(renderer, "ZOMBIE", LOGICAL_W / 2.0f, 50, 5.0f);
    draw_text_centered(renderer, "APOCALYPSE", LOGICAL_W / 2.0f, 100, 3.0f);

    SDL_FPoint mouse = { menu->mouse_x, menu->mouse_y };
    draw_button(renderer, &menu->play_button, "PLAY", SDL_PointInRectFloat(&mouse, &menu->play_button));
    draw_button(renderer, &menu->quit_button, "QUIT", SDL_PointInRectFloat(&mouse, &menu->quit_button));
}