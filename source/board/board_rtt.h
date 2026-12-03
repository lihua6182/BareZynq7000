#ifndef BOARD_RTT_H
#define BOARD_RTT_H

#include <stddef.h>

void board_rtt_init(void);
void board_rtt_write(const char* data, size_t len);
size_t board_rtt_read(char* data, size_t len);

#endif
