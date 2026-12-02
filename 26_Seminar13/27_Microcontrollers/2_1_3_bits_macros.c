//~ 1. Написать пару функций, одна из которых будет устанавливать все биты, а другая — снимать по маске.
//~ Возможное решение: bits.c
//~ Простейшая вещь, но довольно полезная (особенно в контексте того, что именно так работает большинство флешек).

#define RESET_ALL_BITS(arg) ((arg) = 0)
#define SET_ALL_BITS(arg) (*(unsigned int*)arg = ~0)
#define RESET_SOME_BITS(dest,val) ((*(unsigned int*)(dest)&=~(val)) == (val))
#define SET_SOME_BITS(dest,val) ((*(unsigned int*)(dest)|=(val)) == (val))


#include <stdio.h>
#include <stdint.h>

//Начало решения
void set_all_bits (void *arg)
{
    //Писать 0xFFFFFFFFFFFFFFFF тоже не очень,
    //так как мы вообще говоря не знаем длину типа.
    //~0 гарантирует единичные биты.
    * (unsigned int*)arg = ~0;
}

void reset_all_bits (void *arg)
{
    * (unsigned int*)arg = 0;
}

int reset_some_bits(void *dest, unsigned int val)
{
    *(unsigned int*)dest &= val;//приведение типов
    return (*(unsigned int*)dest == val);
}

int set_some_bits(void *dest, unsigned int val)
{
    *(unsigned int*)dest |= val;//приведение типов
    return (*(unsigned int*)dest == val);
}

// Конец решения


int main()
{
    uint32_t a=4095;

    int status = 0;
    SET_ALL_BITS(&a);
    printf("set_all_bits a: %#X\n",a);
    status = RESET_SOME_BITS(&a, 0x25);
    status = printf("reset_some_bits 0x25 %d %#X\n",status, a);
    SET_ALL_BITS(&a);
    printf("set_all_bits a: %#X\n",a);

    return 0;
}


