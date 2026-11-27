#define STM32F411xE
#include "stm32f4xx.h"

void TIM2_IRQHandler(void) {
    if (TIM2->SR & TIM_SR_UIF) {
        TIM2->SR &= ~TIM_SR_UIF;
        GPIOC->ODR ^= (1UL << 13);
    }
}

int main(void) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    GPIOC->MODER &= ~(3UL << (13 * 2));
    GPIOC->MODER |=  (1UL << (13 * 2));
    GPIOC->OTYPER &= ~(1UL << 13);
    GPIOC->ODR |= (1UL << 13);

    GPIOA->MODER &= ~(3UL << (0 * 2));
    GPIOA->PUPDR &= ~(3UL << (0 * 2));
    GPIOA->PUPDR |=  (1UL << (0 * 2));

    TIM2->PSC = 15999;
    TIM2->ARR = 249;
    TIM2->CNT = 0;
    TIM2->DIER |= TIM_DIER_UIE;
    TIM2->SR = 0;
    NVIC_EnableIRQ(TIM2_IRQn);

    while (1) {
        if ((GPIOA->IDR & (1UL << 0)) == 0) {
            if ((TIM2->CR1 & TIM_CR1_CEN) == 0) {
                TIM2->CNT = 0;
                TIM2->CR1 |= TIM_CR1_CEN;
            }
        } else {
            if (TIM2->CR1 & TIM_CR1_CEN) {
                TIM2->CR1 &= ~TIM_CR1_CEN;
                TIM2->CNT = 0;
                GPIOC->ODR |= (1UL << 13);
            }
        }
    }
}