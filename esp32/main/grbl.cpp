#include "config.h"

#include "esp_log.h"
#include <freertos/task.h>

#include <assert.h>
#include <stdlib.h>
#include <string.h>

constexpr const int BUF_SIZE = 127;
constexpr const int READ_TIMEOUT = 3;
constexpr const int PACKET_READ_TICS = 100 / portTICK_PERIOD_MS;

static constexpr const char* TAG = "grbl";

struct Write_item
{
    char* data;
    Write_item* next;
};

static portMUX_TYPE write_queue_mux = portMUX_INITIALIZER_UNLOCKED;
static Write_item* write_queue_head = nullptr;
static Write_item* write_queue_tail = nullptr;
static bool write_in_progress = false;
static TaskHandle_t write_task_handle = nullptr;

static void grbl_write_task(void*)
{
    while (true)
    {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        while (true)
        {
            portENTER_CRITICAL(&write_queue_mux);
            Write_item* item = write_queue_head;
            if (item)
            {
                write_queue_head = item->next;
                if (!write_queue_head)
                    write_queue_tail = nullptr;
                write_in_progress = true;
            }
            else
                write_in_progress = false;
            portEXIT_CRITICAL(&write_queue_mux);

            if (!item)
                break;

            const auto size = strlen(item->data);
            const auto wrote = uart_write_bytes(GRBL_UART_PORT, item->data, size);
            assert(wrote == size);
            free(item->data);
            free(item);

            portENTER_CRITICAL(&write_queue_mux);
            write_in_progress = false;
            portEXIT_CRITICAL(&write_queue_mux);
        }
    }
}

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

    if (xTaskCreate(grbl_write_task, "grbl_uart", 2048, NULL, 5,
                    &write_task_handle) != pdPASS)
    {
        ESP_LOGE(TAG, "Failed to create UART write task");
        abort();
    }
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
    const auto size = strlen(data);
    auto* item = static_cast<Write_item*>(malloc(sizeof(Write_item)));
    if (!item)
    {
        ESP_LOGE(TAG, "Failed to allocate UART queue item");
        return;
    }
    item->data = static_cast<char*>(malloc(size + 1));
    if (!item->data)
    {
        free(item);
        ESP_LOGE(TAG, "Failed to allocate UART queue data");
        return;
    }
    memcpy(item->data, data, size + 1);
    item->next = nullptr;

    portENTER_CRITICAL(&write_queue_mux);
    if (write_queue_tail)
        write_queue_tail->next = item;
    else
        write_queue_head = item;
    write_queue_tail = item;
    portEXIT_CRITICAL(&write_queue_mux);

    assert(write_task_handle);
    xTaskNotifyGive(write_task_handle);
}

bool grbl_write_complete()
{
    portENTER_CRITICAL(&write_queue_mux);
    const bool complete = !write_queue_head && !write_in_progress;
    portEXIT_CRITICAL(&write_queue_mux);
    return complete;
}

// Local Variables:
// compile-command: "cd .. && idf.py build"
// End:
