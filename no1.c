#define STM32F411xE
#include "stm32f4xx.h"

void TIM2_IRQHandler(void) {
    if (TIM2->SR & TIM_SR_UIF) {
        TIM2->SR &= ~TIM_SR_UIF;
        GPIOA->ODR ^= (1UL << 1);
    }
}

void TIM3_IRQHandler(void) {
    if (TIM3->SR & TIM_SR_UIF) {
        TIM3->SR &= ~TIM_SR_UIF;
        GPIOA->ODR ^= (1UL << 2);
    }
}

void TIM4_IRQHandler(void) {
    if (TIM4->SR & TIM_SR_UIF) {
        TIM4->SR &= ~TIM_SR_UIF;
        GPIOA->ODR ^= (1UL << 3);
    }
}

int main(void) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    GPIOA->MODER &= ~((3UL << (1 * 2)) | (3UL << (2 * 2)) | (3UL << (3 * 2)));
    GPIOA->MODER |=  ((1UL << (1 * 2)) | (1UL << (2 * 2)) | (1UL << (3 * 2)));
    GPIOA->OTYPER &= ~((1UL << 1) | (1UL << 2) | (1UL << 3));

    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN | RCC_APB1ENR_TIM3EN | RCC_APB1ENR_TIM4EN;

    TIM2->PSC = 15999;
    TIM2->ARR = 999;
    TIM2->CNT = 0;
    TIM2->DIER |= TIM_DIER_UIE;
    TIM2->SR = 0;
    NVIC_EnableIRQ(TIM2_IRQn);
    TIM2->CR1 |= TIM_CR1_CEN;

    TIM3->PSC = 15999;
    TIM3->ARR = 499;
    TIM3->CNT = 0;
    TIM3->DIER |= TIM_DIER_UIE;
    TIM3->SR = 0;
    NVIC_EnableIRQ(TIM3_IRQn);
    TIM3->CR1 |= TIM_CR1_CEN;

    TIM4->PSC = 15999;
    TIM4->ARR = 199;
    TIM4->CNT = 0;
    TIM4->DIER |= TIM_DIER_UIE;
    TIM4->SR = 0;
    NVIC_EnableIRQ(TIM4_IRQn);
    TIM4->CR1 |= TIM_CR1_CEN;

    while (1) {
        __asm("wfi");
    }
}