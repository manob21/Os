/*
 * Copyright (c) 2022 
 * Computer Science and Engineering, University of Dhaka
 * Credit: CSE Batch 25 (starter) and Prof. Mosaddek Tushar
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE UNIVERSITY AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE UNIVERSITY OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */
 
#include <cm4.h>
#include <sys_clock.h>
#include <syscall.h>


volatile uint32_t mscount = 0;

// SysTick ISR increments ms
void SysTick_Handler(void) {
    mscount++;
}

// SVC stub forwards stack frame to C

/************************************************************************************
* __SysTick_init(uint32_t reload) 
* Initialize SysTick for periodic interrupts.
**************************************************************************************/
void __SysTick_init(uint32_t reload)
{
    mscount = 0;
    SysTick->CTRL = 0;          // Disable SysTick
    SysTick->VAL  = 0;          // Clear current value
    SysTick->LOAD = reload;     // Set reload value
    SysTick->CTRL |= (1UL << 1); // Enable interrupt
    SysTick->CTRL |= (1UL << 2); // Processor clock
    SysTick->CTRL |= (1UL << 0); // Enable SysTick
}

/************************************************************************************
* Enable / Disable SysTick Interrupt
**************************************************************************************/
void SysTickIntDisable(void)
{
    SysTick->CTRL &= ~(1UL << 1);  // Disable interrupt
}

void SysTickIntEnable(void)
{
    SysTick->CTRL |= (1UL << 1);   // Enable interrupt
}

/************************************************************************************
* Enable / Disable SysTick
**************************************************************************************/
void __SysTick_enable(void)
{
    SysTick->CTRL |= (1UL << 0);
}

void __sysTick_disable(void)
{
    SysTick->CTRL &= ~(1UL << 0);
}

/************************************************************************************
* Get current SysTick count (ms since start)
**************************************************************************************/
uint32_t __getSysTickCount(void)
{
    return mscount;
}

/************************************************************************************
* Update SysTick reload value
**************************************************************************************/
void __updateSysTick(uint32_t count)
{
    SysTick->CTRL &= ~(1UL << 0);  // Stop
    SysTick->LOAD  = count;
    SysTick->VAL   = 0;
    mscount        = 0;
    SysTick->CTRL |= (1UL << 0);   // Restart
}

/************************************************************************************
* Time utilities
**************************************************************************************/
uint32_t __getTime(void)     { return mscount; }
uint32_t __get__Second(void) { return mscount / 1000; }
uint32_t __get__Minute(void) { return mscount / 60000; }
uint32_t __get__Hour(void)   { return mscount / 3600000; }

/************************************************************************************
* Blocking delay in ms
**************************************************************************************/
uint8_t ms_delay(uint32_t delay)
{
    uint32_t start = mscount;
    while ((mscount - start) < delay) {
        __WFI(); // Wait for interrupt, low power
    }
    return 0;
}

/************************************************************************************
* Return current tick count
**************************************************************************************/
uint32_t getmsTick(void)
{
    return mscount;
}

/************************************************************************************
* Wait until ms count reaches "delay"
**************************************************************************************/
uint32_t wait_until(uint32_t delay)
{
    while(mscount < delay);
    return 1;
}

/************************************************************************************
* Sleep until interrupt
**************************************************************************************/
void SYS_SLEEP_WFI(void)
{
    __WFI();
}

/************************************************************************************
* Enable FPU
**************************************************************************************/
void __enable_fpu()
{
    SCB->CPACR |= ((0xFUL<<20));
}
