#include <iostream>
#include <clocale>
#include <cstdint>
#include "dynamic_array.h"

static uint16_t array_of_char_to_uint16(const char * str);

int main(int argc, char * argv[])
{
    setlocale(LC_ALL, "Russian");

    typedef enum{ACTUAL_SIZE = 1, LOGIC_SIZE = 2}ARGS;
    unsigned int logic_size {(argc > LOGIC_SIZE) ? (unsigned int)array_of_char_to_uint16(argv[LOGIC_SIZE]) : 0};
    unsigned int actual_size {(argc > ACTUAL_SIZE) ? (unsigned int)array_of_char_to_uint16(argv[ACTUAL_SIZE]) : 0};
    int * arr {(actual_size) ? new int[actual_size] : nullptr};

    try
    {
        while(true)
        {
            int menu {};
            typedef enum { ADDIV = 1, REMOVE = 2 } MENU;
            std::cout << "Для добавления введите \'" << ADDIV << "\', для удаления введите \'" << REMOVE << "\', для выхода введите нечисловой символ: " << std::flush;

            if(!(std::cin >> menu))
            {
                break;
            }

            switch(menu)
            {
                case ADDIV:
                {
                    while(true)
                    {
                        int value = 0;
                        std::cout << "Введите добавляемое числовое значение или нечисловой символ для выхода на уровень выше: ";
                        if(!(std::cin >> value))
                        {
                            std::cin.clear(), std::cin.ignore();
                            break;
                        }
                        append_to_dynamic_array(&arr, logic_size, actual_size, value);
                        std::cout << "Массив: ", print_dynamic_array(arr, logic_size, actual_size);
                    }
                    break;
                }
                case REMOVE:
                {
                    remove_dynamic_array_head(&arr, logic_size, actual_size);
                    std::cout << "Массив: ", print_dynamic_array(arr, logic_size, actual_size);
                    break;
                }
                default:
                {
                    std::cout << "Некорректный ввод!!!" << std::endl;
                }
            }
        }
    }
    catch(const char * error_text)
    {
        std::cout << error_text;
    }

    std::cout << "Завершение работы программы. " << std::endl;

    delete arr, arr = nullptr;
    return 0;
}

static uint16_t array_of_char_to_uint16(const char * str)
{
    uint16_t result = 0;

    while(char symbol = *str++)
    {
        result += (static_cast<uint16_t>((symbol >= '0') && (symbol <= '9'))) * ((result * 9) + static_cast<uint16_t>(symbol - '0'));
    }

    return result;
}
