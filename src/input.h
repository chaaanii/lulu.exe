#ifndef CURSOR_H
#define CURSOR_H

#include <string>

void save_cursor_pos();
void trigger_lulu_input(const std::wstring& key);
void restore_cursor_pos();

void print_cursor_pos();

void start_cursor_force(int x, int y);
void stop_cursor_force();

extern int last_cursor_x;
extern int last_cursor_y;

#endif //CURSOR_H