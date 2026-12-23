/*
 * event_queue.c - Circular event queue (4 slots, IRQ-safe)
 * Decompiled from arm9gui.bin @ 0x0200F000+
 */

#include "gui.h"
#include "gui_structs.h"

static EventQueue g_event_queue;

/*
 * queue_event @ 0x02367B88
 *
 * Adds an event to the queue. IRQ-protected.
 * Returns 1 on success, 0 if queue full.
 */
int queue_event(int event_id)
{
    int result = 0;

    bios_irq_disable();

    if (g_event_queue.count < 4) {
        g_event_queue.events[g_event_queue.write_idx] = event_id;
        g_event_queue.write_idx++;
        if (g_event_queue.write_idx >= 4) {
            g_event_queue.write_idx = 0;
        }
        g_event_queue.count++;
        result = 1;
    }

    bios_irq_enable();
    return result;
}

/*
 * event_queue_peek @ 0x02367B20
 *
 * Returns the next event ID without removing it, or -1 if empty.
 */
int event_queue_peek(void)
{
    if (g_event_queue.count == 0) {
        return -1;
    }
    return g_event_queue.events[g_event_queue.read_idx];
}

/*
 * event_queue_dequeue @ 0x02367B40
 *
 * Removes and returns the next event, or -1 if empty.
 */
int event_queue_dequeue(void)
{
    if (g_event_queue.count == 0) {
        return -1;
    }

    int event = g_event_queue.events[g_event_queue.read_idx];
    g_event_queue.read_idx++;
    if (g_event_queue.read_idx >= 4) {
        g_event_queue.read_idx = 0;
    }
    g_event_queue.count--;
    return event;
}

/*
 * event_queue_reset @ 0x02367BD4
 *
 * Clears the entire queue.
 */
void event_queue_reset(void)
{
    g_event_queue.count = 0;
    g_event_queue.read_idx = 0;
    g_event_queue.write_idx = 0;
    for (int i = 0; i < 4; i++) {
        g_event_queue.events[i] = -1;
    }
}
