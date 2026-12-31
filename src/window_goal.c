#include "app.h"

static Window *s_window;
static GBitmap *s_goal_icon;
static BitmapLayer *s_bitmap_layer;
static Layer *s_badge_layer;
static char s_streak_label[16];
static bool s_exit_app_on_dismiss;
static AppTimer *s_dismiss_timer;

static GFont streak_label_font(void) {
  // Single Gothic string so number + "days" share metrics and stay centered
  size_t len = strlen(s_streak_label);
  if (len >= 10) {
    return fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD);
  }
  if (len >= 8) {
    return fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD);
  }
  return fonts_get_system_font(FONT_KEY_GOTHIC_28_BOLD);
}

static void badge_update_proc(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);
  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_rect(ctx, bounds, 4, GCornersAll);

  GRect text_bounds = grect_inset(bounds, GEdgeInsets(1, 4, 2, 4));
  graphics_context_set_text_color(ctx, GColorBlack);
  graphics_draw_text(ctx, s_streak_label, streak_label_font(), text_bounds,
    GTextOverflowModeTrailingEllipsis, GTextAlignmentCenter, NULL);
}

static void dismiss_goal(void *data) {
  s_dismiss_timer = NULL;
  if (s_exit_app_on_dismiss) {
    window_stack_pop_all(true);
  } else if (s_window) {
    window_stack_remove(s_window, true);
  }
}

static void window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);
  window_set_background_color(window, GColorWhite);

  s_goal_icon = gbitmap_create_with_resource(RESOURCE_ID_IMAGE_TROPHY);
  GRect icon_bounds = gbitmap_get_bounds(s_goal_icon);

  int streak = get_streak_count();
  if (streak < 1) {
    streak = 1;
  }
  snprintf(s_streak_label, sizeof(s_streak_label), "%d %s",
    streak, streak == 1 ? "day" : "days");

  int trophy_y = (bounds.size.h - icon_bounds.size.h) / 2;
  if (trophy_y < 2) {
    trophy_y = 2;
  }
  int trophy_x = (bounds.size.w - icon_bounds.size.w) / 2;

  s_bitmap_layer = bitmap_layer_create(
    GRect(trophy_x, trophy_y, icon_bounds.size.w, icon_bounds.size.h));
  bitmap_layer_set_bitmap(s_bitmap_layer, s_goal_icon);
  bitmap_layer_set_compositing_mode(s_bitmap_layer, GCompOpSet);
  layer_add_child(window_layer, bitmap_layer_get_layer(s_bitmap_layer));

  // Podium is the bottom ~64%–95% of the trophy art — inset badge inside it
  int base_top = trophy_y + (icon_bounds.size.h * 66) / 100;
  int base_bottom = trophy_y + (icon_bounds.size.h * 93) / 100;
  int base_h = base_bottom - base_top;
  int badge_w = (icon_bounds.size.w * 72) / 100;
  int badge_h = (base_h * 52) / 100;
  if (badge_h < 26) {
    badge_h = 26;
  }
  int badge_x = trophy_x + (icon_bounds.size.w - badge_w) / 2;
  int badge_y = base_top + (base_h - badge_h) / 2;

  s_badge_layer = layer_create(GRect(badge_x, badge_y, badge_w, badge_h));
  layer_set_update_proc(s_badge_layer, badge_update_proc);
  layer_add_child(window_layer, s_badge_layer);

  vibes_double_pulse();
  s_dismiss_timer = app_timer_register(10000, dismiss_goal, NULL);
}

static void window_unload(Window *window) {
  if (s_dismiss_timer) {
    app_timer_cancel(s_dismiss_timer);
    s_dismiss_timer = NULL;
  }
  if (s_badge_layer) {
    layer_destroy(s_badge_layer);
    s_badge_layer = NULL;
  }
  if (s_bitmap_layer) {
    bitmap_layer_destroy(s_bitmap_layer);
    s_bitmap_layer = NULL;
  }
  if (s_goal_icon) {
    gbitmap_destroy(s_goal_icon);
    s_goal_icon = NULL;
  }
  s_window = NULL;
}

void show_goal_window(bool exit_app_when_done) {
  s_exit_app_on_dismiss = exit_app_when_done;
  if (!s_window) {
    s_window = window_create();
    window_set_window_handlers(s_window, (WindowHandlers) {
      .load = window_load,
      .unload = window_unload,
    });
  }
  window_stack_push(s_window, true);
}
