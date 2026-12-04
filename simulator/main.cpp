#include <SDL.h>
#include <lvgl.h>
#include <array>
#include <cstring>
#include <cstdio>

namespace {
constexpr int width = 480, height = 320;
SDL_Renderer* renderer;
SDL_Texture* texture;
std::array<uint32_t, width * height> pixels{};
std::array<uint32_t, width * 40> draw_buffer{};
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
void make_screen() {
    auto* screen = lv_screen_active();
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x151922), 0);
    auto* title = lv_label_create(screen);
    lv_label_set_text(title, "Smarthus Panel - simulator");
    lv_obj_set_style_text_color(title, lv_color_white(), 0);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_20, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 24);
    auto* button = lv_button_create(screen);
    lv_obj_set_size(button, 180, 80);
    lv_obj_center(button);
    lv_obj_add_flag(button, LV_OBJ_FLAG_CHECKABLE);
    auto* label = lv_label_create(button);
    lv_label_set_text(label, "Test light");
    lv_obj_center(label);
    auto* note = lv_label_create(screen);
    lv_label_set_text(note, "480 x 320 | Synthetic data | No HA connection");
    lv_obj_set_style_text_color(note, lv_color_white(), 0);
    lv_obj_align(note, LV_ALIGN_BOTTOM_MID, 0, -20);
}
}
int main() {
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
    make_screen();
    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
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
