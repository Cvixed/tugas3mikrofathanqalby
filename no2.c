#define STM32F411xE
#include "stm32f4xx.h"

volatile uint8_t btn_semaphore = 0;

void EXTI0_IRQHandler(void) {
    if (EXTI->PR & (1UL << 0)) {
        EXTI->PR = (1UL << 0);
        EXTI->IMR &= ~(1UL << 0);

        TIM2->CNT = 0;
        TIM2->SR &= ~TIM_SR_UIF;
        TIM2->CR1 |= TIM_CR1_CEN;
    }
}

void TIM2_IRQHandler(void) {
    if (TIM2->SR & TIM_SR_UIF) {
        TIM2->SR &= ~TIM_SR_UIF;
        TIM2->CR1 &= ~TIM_CR1_CEN;

        if ((GPIOA->IDR & (1UL << 0)) == 0) {
            btn_semaphore = 1;
        }

        EXTI->PR = (1UL << 0);
        EXTI->IMR |= (1UL << 0);
    }
}

int main(void) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN;
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    GPIOC->MODER &= ~(3UL << (13 * 2));
    GPIOC->MODER |=  (1UL << (13 * 2));
    GPIOC->OTYPER &= ~(1UL << 13);
    GPIOC->ODR |= (1UL << 13);

    GPIOA->MODER &= ~(3UL << (0 * 2));
    GPIOA->PUPDR &= ~(3UL << (0 * 2));
    GPIOA->PUPDR |=  (1UL << (0 * 2));

    SYSCFG->EXTICR[0] &= ~SYSCFG_EXTICR1_EXTI0;
    EXTI->IMR |= (1UL << 0);
    EXTI->FTSR |= (1UL << 0);
    EXTI->RTSR &= ~(1UL << 0);
    NVIC_SetPriority(EXTI0_IRQn, 1);
    NVIC_EnableIRQ(EXTI0_IRQn);

    TIM2->PSC = 15999;
    TIM2->ARR = 49;
    TIM2->CNT = 0;
    TIM2->DIER |= TIM_DIER_UIE;
    TIM2->SR = 0;
    NVIC_SetPriority(TIM2_IRQn, 2);
    NVIC_EnableIRQ(TIM2_IRQn);

    while (1) {
        if (btn_semaphore) {
            GPIOC->ODR ^= (1UL << 13);
            btn_semaphore = 0;
        }
    }
}