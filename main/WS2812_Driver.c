#include "driver/rmt_common.h"
#include "driver/rmt_encoder.h"
#include "driver/rmt_types.h"
#include "esp_err.h"
#include "hal/rmt_types.h"
#include <driver/rmt_tx.h>
#include <stdint.h>

#define LED_PIN 21
#define BRIGHNTESS 10
#define GRB {255, 255, 0} // a nice yellow color :D

void app_main(void)
{
    // Configure the transmitter
    rmt_tx_channel_config_t tx_config =
        {
            .gpio_num = LED_PIN,
            .clk_src = RMT_CLK_SRC_APB,
            .resolution_hz = 80 * 1000 * 1000,
            .intr_priority = 0,
            .mem_block_symbols = 48,
            .trans_queue_depth = 1
        };

    // Create the transmitter channel
    rmt_channel_handle_t tx_channel;
    ESP_ERROR_CHECK(rmt_new_tx_channel(&tx_config, &tx_channel));

    // Enable the transmitter channel
    ESP_ERROR_CHECK(rmt_enable(tx_channel));

    // Configure transmission
    rmt_transmit_config_t transmission_config = {
      .loop_count = 0,
      .flags = {.eot_level = 0}
    };

    // Define symbols (using the WS2812 datasheet)
    // at 80 MHz, 1 tick = 12.5 nanosecond
    rmt_symbol_word_t low_symbol = {
        .duration0 = 28, .level0 = 1, // LOW = 350 ns
        .duration1 = 110, .level1 = 0 // HIGH = 1375 ns
    };
    rmt_symbol_word_t high_symbol =
        {
            .duration0 = 110, .level0 = 1, // LOW = 1375 ns
            .duration1 = 28, .level1 = 0 // HIGH = 350 ns
        };

    // Create encoder and transmit data
    rmt_bytes_encoder_config_t bytes_encoder_config = {
        .bit0 = low_symbol,
        .bit1 = high_symbol,
        .flags.msb_first = 1
    };

    rmt_encoder_handle_t bytes_encoder = NULL;
    rmt_new_bytes_encoder(&bytes_encoder_config, &bytes_encoder);

    uint8_t data[3] = GRB; for(int i=0; i<3; i++){data[i]=(data[i]*BRIGHNTESS)/100;}
    rmt_transmit(tx_channel, bytes_encoder, &data, sizeof(data), &transmission_config);

}
