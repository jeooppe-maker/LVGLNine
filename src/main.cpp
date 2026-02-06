/*******************************************************************************
 * Adapted main.cpp for LVGL v9.x (adjusted for lv_draw_buf_init signature)
 ******************************************************************************/

#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include <lvgl.h>

#define GFX_BL 38

/* --- Arduino_GFX setup (unchanged) --- */
Arduino_ESP32RGBPanel *bus = new Arduino_ESP32RGBPanel(
  39 /* CS */, 48 /* SCK */, 47 /* SDA */,
  18 /* DE */, 17 /* VSYNC */, 16 /* HSYNC */, 21 /* PCLK */,
  11 /* R0 */, 12 /* R1 */, 13 /* R2 */, 14 /* R3 */, 0 /* R4 */,
  8 /* G0 */, 20 /* G1 */, 3 /* G2 */, 46 /* G3 */, 9 /* G4 */, 10 /* G5 */,
  4 /* B0 */, 5 /* B1 */, 6 /* B2 */, 7 /* B3 */, 15 /* B4 */
);

Arduino_ST7701_RGBPanel *gfx = new Arduino_ST7701_RGBPanel(
  bus, GFX_NOT_DEFINED /* RST */, 0 /* rotation */,
  true /* IPS */, 480 /* width */, 480 /* height */,
  st7701_type1_init_operations, sizeof(st7701_type1_init_operations), true /* BGR */,
  10 /* hsync_front_porch */, 8 /* hsync_pulse_width */, 50 /* hsync_back_porch */,
  10 /* vsync_front_porch */, 8 /* vsync_pulse_width */, 20 /* vsync_back_porch */
);

/* Touch and UI includes (as in your project) */
#include "touch.h"
#include "driver/temp_sensor.h"
#include <stdio.h>
#include "ui/GUI.h"

/* Screen resolution and LVGL buffers */
static uint32_t screenWidth;
static uint32_t screenHeight;

/* Pixel buffer and draw buffer wrapper required by LVGL */
static lv_color_t *disp_draw_buf = nullptr;
static size_t buf_px_cnt = 0;
static lv_draw_buf_t draw_buf1; /* wrapper required by lv_draw_buf_init */

/* LVGL objects for v9 */
static lv_display_t *disp = nullptr;
static lv_indev_t *indev = nullptr;

/* Forward declaration for timer callback used later */
void temp_timer_cb(lv_timer_t * timer);

/* --- Display flush callback (signature expected by your LVGL build) --- */
void my_disp_flush(lv_display_t *display, const lv_area_t *area, uint8_t *px_map)
{
  /* Cast byte buffer to lv_color_t* */
  lv_color_t *color_p = (lv_color_t *)px_map;

  uint32_t w = (uint32_t)(area->x2 - area->x1 + 1);
  uint32_t h = (uint32_t)(area->y2 - area->y1 + 1);

#if (LV_COLOR_16_SWAP != 0)
  gfx->draw16bitBeRGBBitmap(area->x1, area->y1, (uint16_t *)color_p, w, h);
#else
  gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)color_p, w, h);
#endif

  /* Inform LVGL that flushing is done */
  lv_display_flush_ready(display);
}

/* --- Input read callback (v9 style) --- */
void my_touchpad_read(lv_indev_t *drv, lv_indev_data_t *data)
{
  (void)drv;

  if (touch_has_signal())
  {
    if (touch_touched())
    {
      data->state = LV_INDEV_STATE_PR;
      data->point.x = touch_last_x;
      data->point.y = touch_last_y;
    }
    else if (touch_released())
    {
      data->state = LV_INDEV_STATE_REL;
    }
    else
    {
      data->state = LV_INDEV_STATE_REL;
    }
  }
  else
  {
    data->state = LV_INDEV_STATE_REL;
  }
}

/* Example timer callback (implement actual temperature read/update logic here) */
void temp_timer_cb(lv_timer_t * timer)
{
  (void)timer;
  /* Example: read temperature sensor and update UI elements */
  // int t = read_temp_sensor(); // implement or call your sensor read
  // update_label_with_temp(t);
}

/* -------------------- setup & loop -------------------- */
void setup()
{
  pinMode(40, OUTPUT);
  digitalWrite(40, LOW); // реле вимкнене на старті
  Serial.begin(115200);
  Serial.println("LVGL Widgets Demo (adapted for LVGL v9)");

  /* Init touch device */
  touch_init();

  /* Init display hardware */
  gfx->begin(16000000); /* specify data bus speed */
  gfx->fillScreen(BLACK);

#ifdef GFX_BL
  pinMode(GFX_BL, OUTPUT);
  digitalWrite(GFX_BL, HIGH);
#endif

  /* Initialize LVGL */
  lv_init();

  /* Get screen size from gfx */
  screenWidth = gfx->width();
  screenHeight = gfx->height();

  /* Allocate LVGL draw pixel buffer (one buffer, partial rendering).
     Adjust the multiplier (200) if memory is tight. */
#ifdef ESP32
  buf_px_cnt = (size_t)screenWidth * 200;
  disp_draw_buf = (lv_color_t *)heap_caps_malloc(sizeof(lv_color_t) * buf_px_cnt, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
#else
  buf_px_cnt = (size_t)screenWidth * 200;
  disp_draw_buf = (lv_color_t *)malloc(sizeof(lv_color_t) * buf_px_cnt);
#endif

  if (!disp_draw_buf)
  {
    Serial.println("LVGL disp_draw_buf allocate failed!");
    while (1)
      delay(1000);
  }

  /* --- Create LVGL display (v9) --- */
  disp = lv_display_create(screenWidth, screenHeight);
  if (!disp)
  {
    Serial.println("lv_display_create failed!");
    while (1)
      delay(1000);
  }

  /* --- Initialize lv_draw_buf_t wrapper using the correct signature:
     lv_draw_buf_init(lv_draw_buf_t * draw_buf, uint32_t w, uint32_t h,
                      lv_color_format_t cf, uint32_t stride, void * buf, uint32_t buf_size)
     We pass width=screenWidth, height=200 (buffer height in pixels),
     color format: LV_COLOR_FORMAT_NATIVE (use native color format),
     stride: screenWidth (pixels per line),
     buf: disp_draw_buf, buf_size: buf_px_cnt
  */
  lv_draw_buf_init(&draw_buf1,
                   screenWidth,            /* w  */
                   200,                    /* h  (buffer height in pixels) */
                   LV_COLOR_FORMAT_NATIVE, /* color format (native) */
                   screenWidth,            /* stride (pixels per line) */
                   (void *)disp_draw_buf,  /* buffer pointer */
                   (uint32_t)buf_px_cnt);  /* buffer size in pixels */

  /* Attach draw buffer(s) to display. The API expects two lv_draw_buf_t* (buf1, buf2).
     If you only have one buffer, pass the second as nullptr. */
  lv_display_set_draw_buffers(disp, &draw_buf1, nullptr);

  /* Set flush callback (expects uint8_t* px_map in this LVGL build) */
  lv_display_set_flush_cb(disp, my_disp_flush);

  /* --- Input device (pointer) --- */
  indev = lv_indev_create();
  if (!indev)
  {
    Serial.println("lv_indev_create failed!");
  }
  else
  {
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, my_touchpad_read);
  }

  /* Initialize GUI and demos */
  // lv_demo_widgets(); // optional
  GUI_init();

  /* Create a periodic timer (v9) */
  lv_timer_create(temp_timer_cb, 1000, NULL); // оновлювати кожну секунду

  Serial.println("Setup done");
}

void loop()
{
  /* LVGL task handler (v9) */
  lv_timer_handler();
  delay(5);
}
