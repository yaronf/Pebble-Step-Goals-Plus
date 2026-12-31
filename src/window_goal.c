#include "app.h"

static Window *s_window;
static GBitmap *s_goal_icon;
static BitmapLayer *s_bitmap_layer;
static Layer *s_badge_layer;
static char s_streak_num_buffer[8];
static char s_streak_unit_buffer[8];
static bool s_exit_app_on_dismiss;
static AppTimer *s_dismiss_timer;

static GFont streak_font_for(int streak) {
  // Prefer digit height; only shrink when more digits need the width
  if (streak >= 1000) {
    return fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD);
  }
  if (streak >= 100) {
    return fonts_get_system_font(FONT_KEY_GOTHIC_28_BOLD);
  }
  if (streak >= 10) {
    return fonts_get_system_font(FONT_KEY_LECO_32_BOLD_NUMBERS);
  }
  return fonts_get_system_font(FONT_KEY_LECO_32_BOLD_NUMBERS);
}

static void badge_update_proc(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);
  graphics_context_set_fill_color(ctx, GColorPastelYellow);
  graphics_fill_rect(ctx, bounds, 4, GCornersAll);

  int streak = get_streak_count();
  GFont num_font = streak_font_for(streak);
  GFont unit_font = fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD);

  const int pad = 3;
  GRect inner = grect_inset(bounds, GEdgeInsets(pad));

  GSize num_size = graphics_text_layout_get_content_size(
    s_streak_num_buffer, num_font, inner,
    GTextOverflowModeTrailingEllipsis, GTextAlignmentLeft);
  GSize unit_size = graphics_text_layout_get_content_size(
    s_streak_unit_buffer, unit_font, inner,
    GTextOverflowModeTrailingEllipsis, GTextAlignmentLeft);

  int gap = 4;
  int total_w = num_size.w + gap + unit_size.w;
  int start_x = inner.origin.x + (inner.size.w - total_w) / 2;
  if (start_x < inner.origin.x) {
    start_x = inner.origin.x;
  }

  // Vertically center both; give digits a box tall enough for the full glyph
  int num_y = inner.origin.y + (inner.size.h - num_size.h) / 2;
  int unit_y = inner.origin.y + (inner.size.h - unit_size.h) / 2;
  GRect num_rect = GRect(start_x, num_y, num_size.w + 2, num_size.h);
  GRect unit_rect = GRect(start_x + num_size.w + gap, unit_y, unit_size.w + 2, unit_size.h);

  graphics_context_set_text_color(ctx, GColorBlack);
  graphics_draw_text(ctx, s_streak_num_buffer, num_font, num_rect,
    GTextOverflowModeTrailingEllipsis, GTextAlignmentLeft, NULL);
  graphics_draw_text(ctx, s_streak_unit_buffer, unit_font, unit_rect,
    GTextOverflowModeTrailingEllipsis, GTextAlignmentLeft, NULL);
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
  snprintf(s_streak_num_buffer, sizeof(s_streak_num_buffer), "%d", streak);
  snprintf(s_streak_unit_buffer, sizeof(s_streak_unit_buffer),
    streak == 1 ? "day" : "days");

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

  // Cream badge inset inside the gold podium (not taller/wider than the base)
  int base_top = trophy_y + (icon_bounds.size.h * 64) / 100;
  int base_bottom = trophy_y + (icon_bounds.size.h * 94) / 100;
  int base_h = base_bottom - base_top;
  int badge_w = (icon_bounds.size.w * 78) / 100;
  int badge_h = (base_h * 62) / 100;
  if (badge_h < 28) {
    badge_h = 28;
  }
  if (badge_h > base_h - 4) {
    badge_h = base_h - 4;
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
