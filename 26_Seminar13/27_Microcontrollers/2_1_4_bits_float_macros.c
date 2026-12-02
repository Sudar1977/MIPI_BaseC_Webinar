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
    float var = 0.1;
    const uint32_t sign=0x80000000;
      int status = 0;

    printf("value %f\n",var);
    status = SET_SOME_BITS(&var,sign);
    printf("reset_some_bits %d %#X %f\n",status, ~sign, var);
    status = RESET_SOME_BITS( &var, ~sign );
    printf("reset_some_bits %d %#X %f\n",status, sign, var);

    return 0;
}


