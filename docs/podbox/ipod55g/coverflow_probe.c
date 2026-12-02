#include "stock_motion.h"

/* Exercise the branch's production pose, visibility and projection routines. */
int probe(void)
{
    struct stock_flow flow = {0};
    struct stock_visible visible[STOCK_MAX_VISIBLE];
    stock_init(&flow, 20, 8, 0, false);
    stock_scroll(&flow, 1, 0);
    for (unsigned time = 0; time <= STOCK_SCROLL_US; time += 10000) {
        int count = stock_sample(&flow, time, visible);
        if (count < 1 || count > STOCK_MAX_VISIBLE)
            return 1;
        bool selected_visible = false;
        for (int i = 0; i < count; ++i) {
            struct stock_edge edge[2];
            stock_project(visible[i].pose, edge);
            if (visible[i].album == flow.selected) {
                selected_visible = true;
                if (time == STOCK_SCROLL_US &&
                    (edge[0].x >= edge[1].x || edge[0].top >= edge[0].bottom))
                    return 2;
            }
        }
        if (!selected_visible)
            return 3;
    }
    return flow.selected == 9 ? 0 : 4;
}

#ifdef HOST_PROBE
int main(void) { return probe(); }
#endif
