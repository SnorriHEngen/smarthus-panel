#include <SDL.h>
#include "mock_room.h"
#include "../src/smarthus/heat_view.h"
#include "../src/smarthus/living_view.h"
#include "../src/smarthus/tesla_view.h"
#include "../src/smarthus/room_view.h"
#include <lvgl.h>
#include <array>
#include <cstring>
#include <cstdio>

namespace {
int width = 320, height = 480;
SDL_Renderer* renderer;
SDL_Texture* texture;
std::array<uint32_t, 480 * 320> pixels{};
std::array<uint32_t, 480 * 40> draw_buffer{};
int mouse_x = 0, mouse_y = 0;
bool pressed = false;
void flush(lv_display_t* display, const lv_area_t* area, uint8_t* data) {
    const int w = area->x2 - area->x1 + 1;
    for (int y = area->y1; y <= area->y2; ++y)
        std::memcpy(pixels.data() + y * width + area->x1,
                    data + (y - area->y1) * w * 4, w * 4);
    if (lv_display_flush_is_last(display)) {
        SDL_UpdateTexture(texture, nullptr, pixels.data(), width * 4);
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }
    lv_display_flush_ready(display);
}
void read_pointer(lv_indev_t*, lv_indev_data_t* data) {
    data->point.x = mouse_x;
    data->point.y = mouse_y;
    data->state = pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}
MockRoom model;
smarthus::RoomView view(model);
}
int main(int argc, char** argv) {
    const bool smoke = argc == 2 && std::strcmp(argv[1], "--smoke-test") == 0;
    const bool tesla = argc == 2 && std::strcmp(argv[1], "--tesla") == 0;
    const bool heat = argc == 2 && std::strcmp(argv[1], "--heat") == 0;
    const bool mood = argc == 2 && std::strcmp(argv[1], "--mood") == 0;
    if (argc > 1 && !smoke && !tesla && !heat && !mood) return 2;
    if (smoke || tesla) { width=480; height=320; }
    if (smoke) SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    if (SDL_Init(SDL_INIT_VIDEO) != 0) { std::fprintf(stderr, "%s\n", SDL_GetError()); return 1; }
    auto* window = SDL_CreateWindow("Smarthus Panel", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
    renderer = window ? SDL_CreateRenderer(window, -1, 0) : nullptr;
    texture = renderer ? SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, width, height) : nullptr;
    if (!texture) { std::fprintf(stderr, "%s\n", SDL_GetError()); SDL_Quit(); return 1; }
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_NONE);
    lv_init();
    lv_tick_set_cb(SDL_GetTicks);
    auto* display = lv_display_create(width, height);
    lv_display_set_color_format(display, LV_COLOR_FORMAT_XRGB8888);
    lv_display_set_buffers(display, draw_buffer.data(), nullptr, sizeof(draw_buffer), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(display, flush);
    auto* pointer = lv_indev_create();
    lv_indev_set_type(pointer, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(pointer, read_pointer);
    smarthus::LivingView living;
    smarthus::TeslaView car;
    smarthus::HeatView heater;
    smarthus::MoodView moods;
    if (smoke) view.mount(lv_screen_active()); else if(tesla) car.mount(lv_screen_active()); else if(heat) heater.mount(lv_screen_active()); else if(mood) moods.mount(lv_screen_active()); else living.mount(lv_screen_active());
    if (smoke) {
        lv_refr_now(display);
        auto click = [&](int x, int y) {
            mouse_x=x; mouse_y=y; pressed=true; lv_indev_read(pointer);
            pressed=false; lv_indev_read(pointer); lv_refr_now(display);
        };
        click(86,108);
        bool ok = !model.light(0).on;
        click(86,108);
        ok = ok && model.light(0).on;
        click(86,188);
        ok = ok && model.light(0).brightness >= 40 && model.light(0).brightness <= 60;
        auto* surface = SDL_CreateRGBSurfaceWithFormatFrom(pixels.data(), width, height, 32, width*4, SDL_PIXELFORMAT_XRGB8888);
        ok = surface && SDL_SaveBMP(surface, "panel-smoke.bmp") == 0 && ok;
        if(surface) SDL_FreeSurface(surface);
        lv_deinit(); SDL_DestroyTexture(texture); SDL_DestroyRenderer(renderer); SDL_DestroyWindow(window); SDL_Quit();
        return ok ? 0 : 1;
    }
    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_s) {
                auto* surface = SDL_CreateRGBSurfaceWithFormatFrom(pixels.data(), width, height, 32, width*4, SDL_PIXELFORMAT_XRGB8888);
                if (surface) { if(SDL_SaveBMP(surface, "panel-screenshot.bmp") != 0) std::fprintf(stderr, "%s\n", SDL_GetError()); SDL_FreeSurface(surface); }
            }
            if (event.type == SDL_MOUSEMOTION) { mouse_x = event.motion.x; mouse_y = event.motion.y; }
            if (event.type == SDL_MOUSEBUTTONDOWN || event.type == SDL_MOUSEBUTTONUP) {
                mouse_x = event.button.x; mouse_y = event.button.y;
                if (event.button.button == SDL_BUTTON_LEFT) { pressed = event.type == SDL_MOUSEBUTTONDOWN; lv_indev_read(pointer); }
            }
            if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) pressed = false;
        }
        lv_timer_handler();
        SDL_Delay(5);
    }
    lv_deinit();
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
