/*
 * Wrist Light - very simple Pebble app to switch backlight on and off.
 * vim: ts=2 et syn=c
 */

#include <pebble.h>

static Window *s_window;
static TextLayer *s_text_layer = NULL;

#define SETTINGS_MSG "  Go to \n\n" \
                     "   -> Settings\n" \
                     "       `-> Quick Launch\n\n" \
                     "  to bind wristlight\n  to a button." \

static void prv_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  s_text_layer = text_layer_create(GRect(0, 0, bounds.size.w, bounds.size.h));
  layer_add_child(window_layer, text_layer_get_layer(s_text_layer));

  // Started via quick launch - lights on!
  if ( launch_reason() == APP_LAUNCH_QUICK_LAUNCH ) {
    light_enable(true);
    return;
  }

  text_layer_set_font(
          s_text_layer, fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD));
  text_layer_set_text_alignment(s_text_layer, GTextAlignmentLeft);

  // Started via menu.
  if ( launch_reason() == APP_LAUNCH_USER ) {
    text_layer_set_text(s_text_layer,"\n" SETTINGS_MSG);
    return;
  }
    
  // Application was just installed, or configured
  text_layer_set_text( s_text_layer, "  Wristlight added.\n" SETTINGS_MSG);
}
/* -- */

static void prv_window_unload(Window *window) {
  light_enable(false);
  if ( s_text_layer )
    text_layer_destroy(s_text_layer);
}
/* -- */

static void prv_init(void) {
  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers) {
    .load = prv_window_load,
    .unload = prv_window_unload,
  });
  const bool animated = true;
  window_stack_push(s_window, animated);
}
/* -- */

static void prv_deinit(void) {
  window_destroy(s_window);
}
/* -- */

int main(void) {
  prv_init();
  app_event_loop();
  prv_deinit();
}
