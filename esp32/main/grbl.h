#pragma once

#include <stdint.h>

void grbl_init();

int grbl_read(char* buf, size_t buf_size);

void grbl_write(const char* data);

bool grbl_write_complete();

void grbl_flush();
