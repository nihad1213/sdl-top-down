#include "input.h"

#include <math.h>

#define STICK_DEADZONE 0.25f

static SDL_Gamepad *open_first_gamepad(void) {
    int count = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&count);
    SDL_Gamepad *pad = NULL;
    if (ids) {
        if (count > 0) pad = SDL_OpenGamepad(ids[0]);
        SDL_free(ids);
    }
    return pad;
}

void input_init(Input *input) {
    input->move_x = 0.0f;
    input->move_y = 0.0f;
    input->gamepad = open_first_gamepad();
}

void input_handle_event(Input *input, const SDL_Event *event) {
    switch (event->type) {
        case SDL_EVENT_GAMEPAD_ADDED:
            if (!input->gamepad) input->gamepad = SDL_OpenGamepad(event->gdevice.which);
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            if (input->gamepad && SDL_GetGamepadID(input->gamepad) == event->gdevice.which) {
                SDL_CloseGamepad(input->gamepad);
                input->gamepad = NULL;
            }
            break;
        default:
            break;
    }
}

void input_update(Input *input) {
    const bool *keys = SDL_GetKeyboardState(NULL);
    float x = 0.0f, y = 0.0f;

    if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT])  x -= 1.0f;
    if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) x += 1.0f;
    if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP])    y -= 1.0f;
    if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])  y += 1.0f;

    if (input->gamepad) {
        float ax = SDL_GetGamepadAxis(input->gamepad, SDL_GAMEPAD_AXIS_LEFTX) / 32767.0f;
        float ay = SDL_GetGamepadAxis(input->gamepad, SDL_GAMEPAD_AXIS_LEFTY) / 32767.0f;
        if (hypotf(ax, ay) > STICK_DEADZONE) { x += ax; y += ay; }

        if (SDL_GetGamepadButton(input->gamepad, SDL_GAMEPAD_BUTTON_DPAD_LEFT))  x -= 1.0f;
        if (SDL_GetGamepadButton(input->gamepad, SDL_GAMEPAD_BUTTON_DPAD_RIGHT)) x += 1.0f;
        if (SDL_GetGamepadButton(input->gamepad, SDL_GAMEPAD_BUTTON_DPAD_UP))    y -= 1.0f;
        if (SDL_GetGamepadButton(input->gamepad, SDL_GAMEPAD_BUTTON_DPAD_DOWN))  y += 1.0f;
    }

    float len = hypotf(x, y);
    if (len > 1.0f) { x /= len; y /= len; }

    input->move_x = x;
    input->move_y = y;
}

void input_shutdown(Input *input) {
    if (input->gamepad) {
        SDL_CloseGamepad(input->gamepad);
        input->gamepad = NULL;
    }
}