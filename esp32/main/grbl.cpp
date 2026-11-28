#include "config.h"

#include "esp_log.h"

constexpr const int BUF_SIZE = 127;
constexpr const int READ_TIMEOUT = 3;
constexpr const int PACKET_READ_TICS = 100 / portTICK_PERIOD_MS;

static constexpr const char* TAG = "grbl";

void grbl_init()
{
    uart_config_t uart_config = {
        .baud_rate = GRBL_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .rx_flow_ctrl_thresh = 122,
        .source_clk = UART_SCLK_DEFAULT,
    };
    
    ESP_ERROR_CHECK(uart_driver_install(GRBL_UART_PORT, BUF_SIZE * 2,
                                        0, 0, NULL, 0));

    ESP_ERROR_CHECK(uart_param_config(GRBL_UART_PORT, &uart_config));

    ESP_ERROR_CHECK(uart_set_pin(GRBL_UART_PORT, GRBL_TXD, GRBL_RXD,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

    ESP_ERROR_CHECK(uart_set_mode(GRBL_UART_PORT, UART_MODE_UART));

    ESP_ERROR_CHECK(uart_set_rx_timeout(GRBL_UART_PORT, READ_TIMEOUT));

    ESP_LOGI(TAG, "UART driver installed");
}

void grbl_flush()
{
    uart_flush(GRBL_UART_PORT);
}

int grbl_read(char* buf, size_t buf_size)
{
    return uart_read_bytes(GRBL_UART_PORT, reinterpret_cast<uint8_t*>(buf), buf_size, PACKET_READ_TICS);
}

void grbl_write(const char* data)
{
    const auto wrote = uart_write_bytes(GRBL_UART_PORT, data, strlen(data));
    assert(wrote == strlen(data));
}

// Local Variables:
// compile-command: "cd .. && idf.py build"
// End:
