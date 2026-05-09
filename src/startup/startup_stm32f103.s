/**
 * ===========================================================================
 * @file    startup_stm32f103.s
 * @brief   STM32F103 中容量器件启动文件
 * ===========================================================================
 * 本文件实现：
 *   1. 初始化 SP 指针
 *   2. 设置中断向量表
 *   3. 复制 .data 段从 Flash 到 RAM
 *   4. 清零 .bss 段
 *   5. 调用 SystemInit() 配置时钟
 *   6. 跳转到 main()
 *
 * 适用于 STM32F103x8 / STM32F103xB 系列。
 * ===========================================================================
 */

    .syntax unified
    .cpu cortex-m3
    .fpu softvfp
    .thumb

/* ===========================================================================
 * 全局符号 (由链接脚本提供)
 * =========================================================================== */
.global g_pfnVectors
.global Default_Handler

/* ---- 从链接脚本导入的符号 ---- */
.word _sidata      /* .data 段在 Flash 中的起始地址 */
.word _sdata       /* .data 段在 RAM 中的起始地址 */
.word _edata       /* .data 段在 RAM 中的结束地址 */
.word _sbss        /* .bss 段起始地址 */
.word _ebss        /* .bss 段结束地址 */
.word _estack      /* 栈顶地址 (RAM 末尾) */

/* ===========================================================================
 * Reset_Handler: 复位处理函数 - 芯片上电/复位后的入口点
 * =========================================================================== */
    .section .text.Reset_Handler
    .weak Reset_Handler
    .type Reset_Handler, %function
Reset_Handler:
    /* 设置栈指针 */
    ldr sp, =_estack

    /* ---- 复制 .data 段: Flash -> RAM ---- */
    ldr r0, =_sdata      /* RAM 目标起始 */
    ldr r1, =_edata      /* RAM 目标结束 */
    ldr r2, =_sidata     /* Flash 源起始 */
    b .Ldata_cmp
.Ldata_copy:
    ldr r3, [r2], #4     /* 从 Flash 读取一个字 */
    str r3, [r0], #4     /* 写入 RAM */
.Ldata_cmp:
    cmp r0, r1
    blt .Ldata_copy

    /* ---- 清零 .bss 段 ---- */
    ldr r0, =_sbss
    ldr r1, =_ebss
    movs r2, #0
    b .Lbss_cmp
.Lbss_fill:
    str r2, [r0], #4
.Lbss_cmp:
    cmp r0, r1
    blt .Lbss_fill

    /* ---- 调用系统初始化函数 ---- */
    bl SystemInit

    /* ---- 跳转到 main ---- */
    bl main

    /* main 不应返回，若返回则进入死循环 */
.Lloop_forever:
    b .Lloop_forever

    .size Reset_Handler, .-Reset_Handler

/* ===========================================================================
 * Default_Handler: 默认中断处理函数 (未实现的中断将跳转到这里)
 * =========================================================================== */
    .section .text.Default_Handler, "ax", %progbits
Default_Handler:
.Linfinite_loop:
    b .Linfinite_loop
    .size Default_Handler, .-Default_Handler

/* ===========================================================================
 * 中断向量表
 * ===========================================================================
 * STM32F103 中容量器件共 43 个中断源 + 15 个系统异常。
 * 向量表必须位于 Flash 起始地址 (0x08000000)。
 * =========================================================================== */
    .section .isr_vector, "a", %progbits
    .type g_pfnVectors, %object
    .size g_pfnVectors, .-g_pfnVectors

g_pfnVectors:
    /* ---- Cortex-M3 系统异常 ---- */
    .word _estack                  /*  0: 初始栈指针 */
    .word Reset_Handler            /*  1: 复位 */
    .word NMI_Handler              /*  2: NMI */
    .word HardFault_Handler        /*  3: 硬故障 */
    .word MemManage_Handler        /*  4: 内存管理故障 */
    .word BusFault_Handler         /*  5: 总线故障 */
    .word UsageFault_Handler       /*  6: 用法故障 */
    .word 0                        /*  7: 保留 */
    .word 0                        /*  8: 保留 */
    .word 0                        /*  9: 保留 */
    .word 0                        /* 10: 保留 */
    .word SVC_Handler              /* 11: SVCall */
    .word DebugMon_Handler         /* 12: 调试监控 */
    .word 0                        /* 13: 保留 */
    .word PendSV_Handler           /* 14: PendSV */
    .word SysTick_Handler          /* 15: SysTick */

    /* ---- STM32F103 中容量器件外设中断 ---- */
    .word WWDG_IRQHandler               /*  0: 窗口看门狗 */
    .word PVD_IRQHandler                /*  1: 电源电压检测 */
    .word TAMPER_IRQHandler              /*  2: 侵入检测 */
    .word RTC_IRQHandler                /*  3: 实时时钟 */
    .word FLASH_IRQHandler              /*  4: Flash */
    .word RCC_IRQHandler                /*  5: 时钟控制 */
    .word EXTI0_IRQHandler              /*  6: 外部中断线 0 */
    .word EXTI1_IRQHandler              /*  7: 外部中断线 1 */
    .word EXTI2_IRQHandler              /*  8: 外部中断线 2 */
    .word EXTI3_IRQHandler              /*  9: 外部中断线 3 */
    .word EXTI4_IRQHandler              /* 10: 外部中断线 4 */
    .word DMA1_Channel1_IRQHandler      /* 11: DMA1 通道 1 */
    .word DMA1_Channel2_IRQHandler      /* 12: DMA1 通道 2 */
    .word DMA1_Channel3_IRQHandler      /* 13: DMA1 通道 3 */
    .word DMA1_Channel4_IRQHandler      /* 14: DMA1 通道 4 */
    .word DMA1_Channel5_IRQHandler      /* 15: DMA1 通道 5 */
    .word DMA1_Channel6_IRQHandler      /* 16: DMA1 通道 6 */
    .word DMA1_Channel7_IRQHandler      /* 17: DMA1 通道 7 */
    .word ADC1_2_IRQHandler             /* 18: ADC1/ADC2 */
    .word USB_HP_CAN1_TX_IRQHandler     /* 19: USB 高优先级 / CAN1 TX */
    .word USB_LP_CAN1_RX0_IRQHandler    /* 20: USB 低优先级 / CAN1 RX0 */
    .word CAN1_RX1_IRQHandler           /* 21: CAN1 RX1 */
    .word CAN1_SCE_IRQHandler           /* 22: CAN1 SCE */
    .word EXTI9_5_IRQHandler            /* 23: 外部中断线 5-9 */
    .word TIM1_BRK_IRQHandler           /* 24: TIM1 Break */
    .word TIM1_UP_IRQHandler            /* 25: TIM1 Update */
    .word TIM1_TRG_COM_IRQHandler       /* 26: TIM1 Trigger/Commutation */
    .word TIM1_CC_IRQHandler            /* 27: TIM1 Capture Compare */
    .word TIM2_IRQHandler               /* 28: TIM2 */
    .word TIM3_IRQHandler               /* 29: TIM3 */
    .word TIM4_IRQHandler               /* 30: TIM4 */
    .word I2C1_EV_IRQHandler            /* 31: I2C1 Event */
    .word I2C1_ER_IRQHandler            /* 32: I2C1 Error */
    .word I2C2_EV_IRQHandler            /* 33: I2C2 Event */
    .word I2C2_ER_IRQHandler            /* 34: I2C2 Error */
    .word SPI1_IRQHandler               /* 35: SPI1 */
    .word SPI2_IRQHandler               /* 36: SPI2 */
    .word USART1_IRQHandler             /* 37: USART1 */
    .word USART2_IRQHandler             /* 38: USART2 */
    .word USART3_IRQHandler             /* 39: USART3 */
    .word EXTI15_10_IRQHandler          /* 40: 外部中断线 10-15 */
    .word RTCAlarm_IRQHandler           /* 41: RTC 闹钟 */
    .word USBWakeUp_IRQHandler          /* 42: USB 唤醒 */

/* ===========================================================================
 * 弱符号定义: 所有中断处理函数默认指向 Default_Handler
 * 用户可在 C 代码中直接定义同名函数来覆盖。
 * =========================================================================== */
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

    .weak WWDG_IRQHandler
    .thumb_set WWDG_IRQHandler, Default_Handler

    .weak PVD_IRQHandler
    .thumb_set PVD_IRQHandler, Default_Handler

    .weak TAMPER_IRQHandler
    .thumb_set TAMPER_IRQHandler, Default_Handler

    .weak RTC_IRQHandler
    .thumb_set RTC_IRQHandler, Default_Handler

    .weak FLASH_IRQHandler
    .thumb_set FLASH_IRQHandler, Default_Handler

    .weak RCC_IRQHandler
    .thumb_set RCC_IRQHandler, Default_Handler

    .weak EXTI0_IRQHandler
    .thumb_set EXTI0_IRQHandler, Default_Handler

    .weak EXTI1_IRQHandler
    .thumb_set EXTI1_IRQHandler, Default_Handler

    .weak EXTI2_IRQHandler
    .thumb_set EXTI2_IRQHandler, Default_Handler

    .weak EXTI3_IRQHandler
    .thumb_set EXTI3_IRQHandler, Default_Handler

    .weak EXTI4_IRQHandler
    .thumb_set EXTI4_IRQHandler, Default_Handler

    .weak DMA1_Channel1_IRQHandler
    .thumb_set DMA1_Channel1_IRQHandler, Default_Handler

    .weak DMA1_Channel2_IRQHandler
    .thumb_set DMA1_Channel2_IRQHandler, Default_Handler

    .weak DMA1_Channel3_IRQHandler
    .thumb_set DMA1_Channel3_IRQHandler, Default_Handler

    .weak DMA1_Channel4_IRQHandler
    .thumb_set DMA1_Channel4_IRQHandler, Default_Handler

    .weak DMA1_Channel5_IRQHandler
    .thumb_set DMA1_Channel5_IRQHandler, Default_Handler

    .weak DMA1_Channel6_IRQHandler
    .thumb_set DMA1_Channel6_IRQHandler, Default_Handler

    .weak DMA1_Channel7_IRQHandler
    .thumb_set DMA1_Channel7_IRQHandler, Default_Handler

    .weak ADC1_2_IRQHandler
    .thumb_set ADC1_2_IRQHandler, Default_Handler

    .weak USB_HP_CAN1_TX_IRQHandler
    .thumb_set USB_HP_CAN1_TX_IRQHandler, Default_Handler

    .weak USB_LP_CAN1_RX0_IRQHandler
    .thumb_set USB_LP_CAN1_RX0_IRQHandler, Default_Handler

    .weak CAN1_RX1_IRQHandler
    .thumb_set CAN1_RX1_IRQHandler, Default_Handler

    .weak CAN1_SCE_IRQHandler
    .thumb_set CAN1_SCE_IRQHandler, Default_Handler

    .weak EXTI9_5_IRQHandler
    .thumb_set EXTI9_5_IRQHandler, Default_Handler

    .weak TIM1_BRK_IRQHandler
    .thumb_set TIM1_BRK_IRQHandler, Default_Handler

    .weak TIM1_UP_IRQHandler
    .thumb_set TIM1_UP_IRQHandler, Default_Handler

    .weak TIM1_TRG_COM_IRQHandler
    .thumb_set TIM1_TRG_COM_IRQHandler, Default_Handler

    .weak TIM1_CC_IRQHandler
    .thumb_set TIM1_CC_IRQHandler, Default_Handler

    .weak TIM2_IRQHandler
    .thumb_set TIM2_IRQHandler, Default_Handler

    .weak TIM3_IRQHandler
    .thumb_set TIM3_IRQHandler, Default_Handler

    .weak TIM4_IRQHandler
    .thumb_set TIM4_IRQHandler, Default_Handler

    .weak I2C1_EV_IRQHandler
    .thumb_set I2C1_EV_IRQHandler, Default_Handler

    .weak I2C1_ER_IRQHandler
    .thumb_set I2C1_ER_IRQHandler, Default_Handler

    .weak I2C2_EV_IRQHandler
    .thumb_set I2C2_EV_IRQHandler, Default_Handler

    .weak I2C2_ER_IRQHandler
    .thumb_set I2C2_ER_IRQHandler, Default_Handler

    .weak SPI1_IRQHandler
    .thumb_set SPI1_IRQHandler, Default_Handler

    .weak SPI2_IRQHandler
    .thumb_set SPI2_IRQHandler, Default_Handler

    .weak USART1_IRQHandler
    .thumb_set USART1_IRQHandler, Default_Handler

    .weak USART2_IRQHandler
    .thumb_set USART2_IRQHandler, Default_Handler

    .weak USART3_IRQHandler
    .thumb_set USART3_IRQHandler, Default_Handler

    .weak EXTI15_10_IRQHandler
    .thumb_set EXTI15_10_IRQHandler, Default_Handler

    .weak RTCAlarm_IRQHandler
    .thumb_set RTCAlarm_IRQHandler, Default_Handler

    .weak USBWakeUp_IRQHandler
    .thumb_set USBWakeUp_IRQHandler, Default_Handler