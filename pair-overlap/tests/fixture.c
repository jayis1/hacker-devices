/* Author: jayis1. SPDX-License-Identifier: GPL-2.0-only */
/* Synthetic owner-run trace, emitted by the real production encoder. */
#include "engine.h"
#include "wire.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static Ledger s;
static void emit(void)
{
    char b[768]; size_t n=wire_status(b,sizeof b,&s);
    assert(n); assert(fwrite(b,1,n,stdout)==n);
}
static void hold(unsigned raw,unsigned ticks)
{
    while(ticks--) ledger_sample(&s,s.now+1,(uint8_t)raw);
}
static void op(unsigned tag,unsigned release)
{
    hold(tag,12); hold(tag|(release?8:4),6); hold(tag,6); emit();
}
int main(int argc,char **argv)
{
    char b[768]; size_t n=wire_policy(b,sizeof b); fwrite(b,1,n,stdout);
    ledger_init(&s); hold(0,20); emit();
    op(0,0); op(1,0); op(0,1); op(0,0); op(1,1); op(0,1);
    if(argc>1 && !strcmp(argv[1],"early")) { op(2,0); op(2,1); }
    return 0;
}
