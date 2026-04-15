#include <iostream>
#include "dynamic_array.h"

void print_dynamic_array(int * arr, unsigned int logic_size, unsigned int actual_size)
{
    if(!dynamic_array_is_consenst(arr, logic_size, actual_size))
    {
        throw "\nERROR: Функция \'print_dynamic_array\'. Некорректный массив на входе.\n";
    }

    if(arr != nullptr)
    {
        for(unsigned int index = 0; index < actual_size; index++)
        {
            (index < logic_size) ? std::cout << arr[index] : std::cout << "_";
            std::cout << ((index < (actual_size - 1)) ? " " : "");
        }
    }
    std::cout << std::endl;
}

void append_to_dynamic_array(int ** arr, unsigned int & logic_size, unsigned int & actual_size, int value)
{
    if(!dynamic_array_is_consenst(*arr, logic_size, actual_size))
    {
        throw "\nERROR: Функция \'append_to_dynamic_array\'. Некорректный массив на входе.\n";
    }

    if((*arr) != nullptr)
    {
        if(logic_size >= actual_size)
        {
            actual_size <<= 1;
            int * arr_new = new int[actual_size];
            for(unsigned int index = 0; index < (actual_size >> 1); index++)
            {
                arr_new[index] = (*arr)[index];
            }
            delete [] (*arr), (*arr) = arr_new;
        }
    }
    else
    {
        actual_size = 2;
        (*arr) = new int[actual_size];
    }

    (*arr)[logic_size++] = value;
}

void remove_dynamic_array_head(int ** arr, unsigned int & logic_size, unsigned int & actual_size)
{
    if(!dynamic_array_is_consenst(*arr, logic_size, actual_size))
    {
        throw "\nERROR: Функция \'remove_dynamic_array_head\'. Некорректный массив на входе.\n";
    }

    if((*arr) != nullptr)
    {
        if(logic_size > 1)
        {
            for(unsigned int index = 0; index < (logic_size - 1); index++)
            {
                (*arr)[index] = (*arr)[index + 1];
            }
            --logic_size;

            if((logic_size * 3) <= actual_size)
            {
                actual_size /= 3;
                int * arr_new = new int[actual_size];
                for(unsigned int index = 0; index < logic_size; index++)
                {
                    arr_new[index] = (*arr)[index];
                }
                delete [] (*arr), (*arr) = arr_new;
            }
        }
        else
        {
            delete (*arr), (*arr) = nullptr;
            logic_size = 0;
            actual_size = 0;
        }
    }
}

bool dynamic_array_is_consenst(int * arr, unsigned int logic_size, unsigned int actual_size)
{
    return
    !
    (
        (logic_size > actual_size)
        ||
        ((arr == nullptr) && ( logic_size || actual_size))
        ||
        ((arr != nullptr) && (actual_size == 0))
    );
}
