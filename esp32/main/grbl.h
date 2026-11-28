#pragma once

#include <stdint.h>

void grbl_init();

int grbl_read(char* buf, size_t buf_size);

void grbl_write(const char* data);

void grbl_flush();
