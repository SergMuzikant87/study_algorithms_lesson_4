#pragma once

void print_dynamic_array(int * arr, unsigned int logic_size, unsigned int actual_size);
void append_to_dynamic_array(int ** arr, unsigned int & logic_size, unsigned int & actual_size, int value);
void remove_dynamic_array_head(int ** arr, unsigned int & logic_size, unsigned int & actual_size);
bool dynamic_array_is_consenst(int * arr, unsigned int logic_size, unsigned int actual_size);
