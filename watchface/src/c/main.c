// Steck: a watchface that shows the time and a greeting, centered on the
// visible part of the screen (round and rectangular, with or without a
// timeline quick view).
#include <pebble.h>

#define TIME_HEIGHT 50
#define GREETING_HEIGHT 30

static Window *s_window;
static TextLayer *s_time_layer;
static TextLayer *s_greeting_layer;
static char s_time_text[8];

// Places both text layers as one centered block inside the visible area.
static void layout(void) {
  Layer *root = window_get_root_layer(s_window);
  GRect area = layer_get_unobstructed_bounds(root);
  int16_t top = area.origin.y + (area.size.h - TIME_HEIGHT - GREETING_HEIGHT) / 2;
  layer_set_frame(text_layer_get_layer(s_time_layer),
                  GRect(area.origin.x, top, area.size.w, TIME_HEIGHT));
  layer_set_frame(text_layer_get_layer(s_greeting_layer),
                  GRect(area.origin.x, top + TIME_HEIGHT, area.size.w, GREETING_HEIGHT));
}

static void update_time(struct tm *t) {
  if (clock_is_24h_style()) {
    strftime(s_time_text, sizeof(s_time_text), "%H:%M", t);
    text_layer_set_text(s_time_layer, s_time_text);
  } else {
    strftime(s_time_text, sizeof(s_time_text), "%I:%M", t);
    // 12-hour time has no leading zero: 02:05 shows as 2:05.
    text_layer_set_text(s_time_layer, s_time_text[0] == '0' ? s_time_text + 1 : s_time_text);
  }
}

static void tick_handler(struct tm *t, TimeUnits units_changed) {
  update_time(t);
}

static void unobstructed_change(AnimationProgress progress, void *ctx) {
  layout();
}

static TextLayer *make_text_layer(Layer *root, const char *font_key) {
  TextLayer *layer = text_layer_create(GRectZero);
  text_layer_set_background_color(layer, GColorClear);
  text_layer_set_text_color(layer, GColorWhite);
  text_layer_set_font(layer, fonts_get_system_font(font_key));
  text_layer_set_text_alignment(layer, GTextAlignmentCenter);
  layer_add_child(root, text_layer_get_layer(layer));
  return layer;
}

static void window_load(Window *window) {
  Layer *root = window_get_root_layer(window);
  s_time_layer = make_text_layer(root, FONT_KEY_LECO_42_NUMBERS);
  s_greeting_layer = make_text_layer(root, FONT_KEY_GOTHIC_24_BOLD);
  text_layer_set_text(s_greeting_layer, "Hello, world");
  layout();
}

static void window_unload(Window *window) {
  text_layer_destroy(s_greeting_layer);
  text_layer_destroy(s_time_layer);
}

static void init(void) {
  s_window = window_create();
  window_set_background_color(s_window, GColorBlack);
  window_set_window_handlers(s_window, (WindowHandlers){
    .load = window_load,
    .unload = window_unload,
  });
  window_stack_push(s_window, false);

  time_t now = time(NULL);
  update_time(localtime(&now));
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);

  unobstructed_area_service_subscribe((UnobstructedAreaHandlers){
    .change = unobstructed_change,
  }, NULL);
}

static void deinit(void) {
  tick_timer_service_unsubscribe();
  unobstructed_area_service_unsubscribe();
  window_destroy(s_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
