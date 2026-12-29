.syntax unified
.cpu cortex-m3
.thumb

.section .isr_vector,"a",%progbits
.global g_pfnVectors
.global Default_Handler

g_pfnVectors:
    .word _estack          /* 初始 MSP */
    .word Reset_Handler
    .word NMI_Handler
    .word HardFault_Handler
    .word MemManage_Handler
    .word BusFault_Handler
    .word UsageFault_Handler
    .word 0, 0, 0, 0
    .word SVC_Handler
    .word DebugMon_Handler
    .word 0
    .word PendSV_Handler
    .word SysTick_Handler
    .word WWDG_IRQHandler
    .word PVD_IRQHandler
    .word TAMPER_IRQHandler
    .word RTC_IRQHandler
    .word FLASH_IRQHandler
    .word RCC_IRQHandler
    .word EXTI0_IRQHandler
    .word EXTI1_IRQHandler
    .word EXTI2_IRQHandler
    .word EXTI3_IRQHandler
    .word EXTI4_IRQHandler
    .word DMA1_Channel1_IRQHandler
    .word DMA1_Channel2_IRQHandler
    .word DMA1_Channel3_IRQHandler
    .word DMA1_Channel4_IRQHandler
    .word DMA1_Channel5_IRQHandler
    .word DMA1_Channel6_IRQHandler
    .word DMA1_Channel7_IRQHandler
    .word ADC1_2_IRQHandler
    .word USB_HP_CAN_TX_IRQHandler
    .word USB_LP_CAN_RX0_IRQHandler
    .word CAN_RX1_IRQHandler
    .word CAN_SCE_IRQHandler
    .word EXTI9_5_IRQHandler
    .word TIM1_BRK_IRQHandler
    .word TIM1_UP_IRQHandler
    .word TIM1_TRG_COM_IRQHandler
    .word TIM1_CC_IRQHandler
    .word TIM2_IRQHandler
    .word TIM3_IRQHandler
    .word TIM4_IRQHandler
    .word I2C1_EV_IRQHandler
    .word I2C1_ER_IRQHandler
    .word I2C2_EV_IRQHandler
    .word I2C2_ER_IRQHandler
    .word SPI1_IRQHandler
    .word SPI2_IRQHandler
    .word USART1_IRQHandler
    .word USART2_IRQHandler
    .word USART3_IRQHandler
    .word EXTI15_10_IRQHandler
    .word RTC_Alarm_IRQHandler
    .word USBWakeUp_IRQHandler
    .word 0, 0, 0, 0, 0, 0, 0
    .word BOOTRAM_IRQHandler
    .word 0, 0, 0, 0
    .word TIM5_IRQHandler
    .word SPI3_IRQHandler
    .word UART4_IRQHandler
    .word UART5_IRQHandler
    .word TIM6_DAC_IRQHandler
    .word TIM7_IRQHandler
    .word DMA2_Channel1_IRQHandler
    .word DMA2_Channel2_IRQHandler
    .word DMA2_Channel3_IRQHandler
    .word DMA2_Channel4_IRQHandler
    .word DMA2_Channel5_IRQHandler
    .word ETH_IRQHandler
    .word ETH_WKUP_IRQHandler
    .word CAN2_TX_IRQHandler
    .word CAN2_RX0_IRQHandler
    .word CAN2_RX1_IRQHandler
    .word CAN2_SCE_IRQHandler
    .word OTG_FS_IRQHandler
    .word 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    .word DMA2_Channel6_IRQHandler
    .word DMA2_Channel7_IRQHandler
    .word DMA2_Channel8_IRQHandler
    .word DMA2_Channel9_IRQHandler
    .word 0, 0, 0
    .word DMA2_Channel10_IRQHandler

.section .text
.thumb_func
.global Reset_Handler
Reset_Handler:
    ldr r0, =_estack
    mov sp, r0

    /* 把 .data 段从 Flash 复制到 RAM */
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata
1:  cmp r1, r2
    itt lo
    ldrlo r3, [r0], #4
    strlo r3, [r1], #4
    blo 1b

    /* 清零 .bss 段 */
    ldr r1, =_sbss
    ldr r2, =_ebss
    movs r0, #0
2:  cmp r1, r2
    it lo
    strlo r0, [r1], #4
    blo 2b

    bl SystemInit
    bl main
    b Default_Handler

.thumb_func
.global Default_Handler
Default_Handler:
    b Default_Handler

.weak NMI_Handler
.thumb_set NMI_Handler, Default_Handler
.weak HardFault_Handler
.thumb_set HardFault_Handler, Default_Handler
.weak MemManage_Handler
.thumb_set MemManage_Handler, Default_Handler
.weak BusFault_Handler
.thumb_set BusFault_Handler, Default_Handler
.weak UsageFault_Handler
.thumb_set UsageFault_Handler, Default_Handler
.weak SVC_Handler
.thumb_set SVC_Handler, Default_Handler
.weak DebugMon_Handler
.thumb_set DebugMon_Handler, Default_Handler
.weak PendSV_Handler
.thumb_set PendSV_Handler, Default_Handler
.weak SysTick_Handler
.thumb_set SysTick_Handler, Default_Handler

.macro irq_handler name
.weak \name
.thumb_set \name, Default_Handler
.endm

irq_handler WWDG_IRQHandler
irq_handler PVD_IRQHandler
irq_handler TAMPER_IRQHandler
irq_handler RTC_IRQHandler
irq_handler FLASH_IRQHandler
irq_handler RCC_IRQHandler
irq_handler EXTI0_IRQHandler
irq_handler EXTI1_IRQHandler
irq_handler EXTI2_IRQHandler
irq_handler EXTI3_IRQHandler
irq_handler EXTI4_IRQHandler
irq_handler DMA1_Channel1_IRQHandler
irq_handler DMA1_Channel2_IRQHandler
irq_handler DMA1_Channel3_IRQHandler
irq_handler DMA1_Channel4_IRQHandler
irq_handler DMA1_Channel5_IRQHandler
irq_handler DMA1_Channel6_IRQHandler
irq_handler DMA1_Channel7_IRQHandler
irq_handler ADC1_2_IRQHandler
irq_handler USB_HP_CAN_TX_IRQHandler
irq_handler USB_LP_CAN_RX0_IRQHandler
irq_handler CAN_RX1_IRQHandler
irq_handler CAN_SCE_IRQHandler
irq_handler EXTI9_5_IRQHandler
irq_handler TIM1_BRK_IRQHandler
irq_handler TIM1_UP_IRQHandler
irq_handler TIM1_TRG_COM_IRQHandler
irq_handler TIM1_CC_IRQHandler
irq_handler TIM2_IRQHandler
irq_handler TIM3_IRQHandler
irq_handler TIM4_IRQHandler
irq_handler I2C1_EV_IRQHandler
irq_handler I2C1_ER_IRQHandler
irq_handler I2C2_EV_IRQHandler
irq_handler I2C2_ER_IRQHandler
irq_handler SPI1_IRQHandler
irq_handler SPI2_IRQHandler
irq_handler USART1_IRQHandler
irq_handler USART2_IRQHandler
irq_handler USART3_IRQHandler
irq_handler EXTI15_10_IRQHandler
irq_handler RTC_Alarm_IRQHandler
irq_handler USBWakeUp_IRQHandler
irq_handler BOOTRAM_IRQHandler
irq_handler TIM5_IRQHandler
irq_handler SPI3_IRQHandler
irq_handler UART4_IRQHandler
irq_handler UART5_IRQHandler
irq_handler TIM6_DAC_IRQHandler
irq_handler TIM7_IRQHandler
irq_handler DMA2_Channel1_IRQHandler
irq_handler DMA2_Channel2_IRQHandler
irq_handler DMA2_Channel3_IRQHandler
irq_handler DMA2_Channel4_IRQHandler
irq_handler DMA2_Channel5_IRQHandler
irq_handler ETH_IRQHandler
irq_handler ETH_WKUP_IRQHandler
irq_handler CAN2_TX_IRQHandler
irq_handler CAN2_RX0_IRQHandler
irq_handler CAN2_RX1_IRQHandler
irq_handler CAN2_SCE_IRQHandler
irq_handler OTG_FS_IRQHandler
irq_handler DMA2_Channel6_IRQHandler
irq_handler DMA2_Channel7_IRQHandler
irq_handler DMA2_Channel8_IRQHandler
irq_handler DMA2_Channel9_IRQHandler
irq_handler DMA2_Channel10_IRQHandler

.end
