#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "config.h"
#include "rtdb.h"

void display_thread(void *arg1, void *arg2, void *arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);

    while (1) {
        struct SystemState st = rtdb_read_all();

        printk("\033[2J\033[H"); // Limpa ecrã
        printk("=== SETR - CONTROLO TERMICO ===\n");
        printk("Sistema:   %s\n", st.system_on ? "ON" : "OFF");
        
        // Cast para int para evitar avisos do compilador com %d
        printk("Setpoint:  %d C\n", (int)st.setpoint_temp);
        printk("Atual:     %d C\n", (int)st.current_temp);
        
        printk("Atuacao:   %d %%\n", st.actuation);
        printk("------------------------------\n");
        printk("SW0: ON/OFF | SW1: SP++ | SW2: SP--\n");

        k_msleep(PER_DISPLAY_MS);
    }
}