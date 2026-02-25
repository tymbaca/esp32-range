#include "driver/gpio.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "esp_random.h"
#include "esp_timer.h"

#include "esp_lcd_panel_commands.h"
#include "esp_lcd_panel_dev.h"
#include "esp_lcd_panel_interface.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_st7735.h"
#include "hal/spi_types.h"

#define LED 2

#define PIN_NUM_SCLK 18
#define PIN_NUM_MOSI 23
#define PIN_NUM_LCD_DC 2
#define PIN_NUM_LCD_CS 5
#define PIN_NUM_RST 4

#define LCD_PIXEL_CLOCK_HZ 20 * 1000 * 1000
#define LCD_CMD_BITS 8
#define LCD_PARAM_BITS 8

#define LCD_V_RES 128
#define LCD_H_RES 160
#define LCD_HOST SPI3_HOST

esp_lcd_panel_handle_t init_display(void) {
        spi_bus_config_t buscfg = {
                .sclk_io_num = PIN_NUM_SCLK,
                .mosi_io_num = PIN_NUM_MOSI,
                .miso_io_num = -1,
                .quadwp_io_num = -1,                                  // Quad SPI LCD driver is not yet supported
                .quadhd_io_num = -1,                                  // Quad SPI LCD driver is not yet supported
                .max_transfer_sz = LCD_H_RES * 80 * sizeof(uint16_t), // transfer 80 lines of pixels (assume pixel
                                                                      // is RGB565) at most in one SPI transaction
        };
        ESP_ERROR_CHECK(spi_bus_initialize(LCD_HOST, &buscfg, SPI_DMA_CH_AUTO)); // Enable the DMA feature

        esp_lcd_panel_io_handle_t io_handle = NULL;
        esp_lcd_panel_io_spi_config_t io_config = {
                .dc_gpio_num = PIN_NUM_LCD_DC,
                .cs_gpio_num = PIN_NUM_LCD_CS,
                .pclk_hz = LCD_PIXEL_CLOCK_HZ,
                .lcd_cmd_bits = LCD_CMD_BITS,
                .lcd_param_bits = LCD_PARAM_BITS,
                .spi_mode = 0,
                .trans_queue_depth = 10,
        };
        // Attach the LCD to the SPI bus
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)LCD_HOST, &io_config, &io_handle));

        esp_lcd_panel_handle_t panel_handle = NULL;
        esp_lcd_panel_dev_config_t panel_config = {
                .reset_gpio_num = PIN_NUM_RST,
                .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
                .bits_per_pixel = 16,
        };
        // Create LCD panel handle for ST7789, with the SPI IO device handle
        ESP_ERROR_CHECK(esp_lcd_new_panel_st7735(io_handle, &panel_config, &panel_handle));

        esp_lcd_panel_reset(panel_handle);
        esp_lcd_panel_init(panel_handle);

        return panel_handle;
}

void app_main(void) {
        char *outTaskName = pcTaskGetName(NULL);
        ESP_LOGI(outTaskName, "Hellope form C++!");

        for (;;) {
                int64_t now = esp_timer_get_time();
                uint32_t rand_val = esp_random();

                ESP_LOGI(outTaskName, "blink: rand: %u, time: %ld ms", rand_val, now);

                // gpio_set_level(LED, 1);
                // vTaskDelay(100 / portTICK_PERIOD_MS);
                // gpio_set_level(LED, 0);
                vTaskDelay(1000 / portTICK_PERIOD_MS);
        }
}
