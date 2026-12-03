/* Author: jayis1. SPDX-License-Identifier: GPL-2.0-only */
/* Synthetic observations from the production engine and encoder. */
#include "engine.h"
#include "wire.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static Ledger s;
static uint32_t now;
static char output[768];
static void snapshot(void)
{
    size_t n=wire_status(output,sizeof output,&s);
    assert(n); fwrite(output,1,n,stdout);
}
static void hold(unsigned raw,unsigned count)
{
    while(count--) ledger_sample(&s,++now,raw);
}
static void op(unsigned tag,bool alloc)
{
    hold(tag,12); hold(tag|(alloc?4:8),6); hold(tag,6); snapshot();
}
int main(int argc, char **argv)
{
    ledger_init(&s);
    size_t n=wire_policy(output,sizeof output); fwrite(output,1,n,stdout);
    hold(0,20); snapshot();
    op(0,true); op(1,true); op(2,true);
    assert(!s.halted && s.active==7);
    if(argc==2 && !strcmp(argv[1],"legal")) {
        op(0,false); op(1,false); op(2,false);
        op(3,true); op(1,true); /* disconnected singletons permitted */
        assert(!s.halted && s.active==10 && s.completed==3);
        return 0;
    }
    op(1,false); /* Removing the middle splits [0,1,2]. */
    assert(s.faults==UQ_SPLIT && s.active==7 && !s.completed);
    return 0;
}
