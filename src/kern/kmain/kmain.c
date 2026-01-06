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

#include <sys_init.h>
#include <cm4.h>
#include <kmain.h>
#include <stdint.h>
#include <sys_usart.h>
#include <kstdio.h>
#include <sys_rtc.h>
#include <kstring.h>
#include <unistd.h>
#include <kunistd.h>
#include <ktimes.h>

#ifndef DEBUG
#define DEBUG 1
#endif

typedef uint32_t pid_t;
typedef uint32_t time_t;
int counter = 0;
int reboot_iterations = 2;

void print_every_second(void);
void test(void);

extern void __SysTick_init(uint32_t reload);
extern uint32_t SystemCoreClock;

void kmain(void)
{
    __sys_init();
    kprintf("\n=== DUOS Kernel Started ===\n");
    kprintf("System initialization complete\n");
    
    while (1)
    {
        kprintf("Loop %d - System running after syscall test\n", ++counter);
        test();
        ms_delay(2000);
    }
}

void test(void)
{
    kprintf("Testing syscalls...\r\n");
    kprintf("Testing read syscall - Type a string (max 200) and press Enter:");
    ms_delay(60);
    char input[200];
    int read_bytes = read(STDIN_FILENO, input, sizeof(input));
    if(read_bytes > 0) {
        input[read_bytes] = '\0'; // Null-terminate the string
        kprintf("\r\nRead %d bytes:You typed: %s\r\n",read_bytes , input);
    } else {
        kprintf("\r\nRead error or no input.\r\n");
    }
    kprintf("\nRead call is complete\n");

    
    // Test getpid syscall
    kprintf("Calling getpid...\r\n");
    uint32_t pid = getpid();
    kprintf("Process ID: %d\r\n", pid);
    
    // // Test time syscall
    kprintf("Calling getSysTickTime...\r\n");
    uint32_t time = getSysTickTime();
    kprintf("System time: %d ms\r\n", time);
    kprintf("Testing Sys_write........\n");
    write(STDOUT_FILENO,"Testing write syscalls\n", 24);

    if (counter == reboot_iterations)
    {
        kprintf("\n%d iterations have been done. Will reboot after 5 seconds using sys_reboot.\n", reboot_iterations);
        ms_delay(5000);
        reboot();
    }
}

void print_every_second(void) {
    static uint32_t last_time = 0;
    if (__get__Second() > last_time ) { 
        last_time = __get__Second();
        kprintf("%d second has passed!\n", __get__Second());
    }
}
