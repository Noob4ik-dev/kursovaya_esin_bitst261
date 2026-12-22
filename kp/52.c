#include "calculations.h"
#include <locale.h>
#include <stdlib.h>

int main(void)
{
    char name[256] = "data.txt";
    system("chcp 65001 > nul");
    setlocale(LC_ALL, ".UTF8");
    setlocale(LC_NUMERIC, "C");

    return run_menu(name);
}