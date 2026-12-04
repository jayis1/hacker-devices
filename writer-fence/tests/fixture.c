/* Author: jayis1. Synthetic input, not a physical capture. */
#include "engine.h"
#include "wire.h"
#include <assert.h>
#include <stdio.h>
static void output(const char *data, size_t n)
{
    assert(n);
    assert(fwrite(data,1,n,stdout)==n);
}
int main(void)
{
    Ledger s;
    char line[768];
    ledger_init(&s);
    output(line,wire_boot(line,sizeof line,42));
    output(line,wire_policy(line,sizeof line));
    /* sharing -> demand -> reader exit/reentry (barge) -> drain -> writer */
    const unsigned words[]={0,4,12,13,9,13,1,3,2,0,14,12,0};
    uint32_t now=0;
    for (unsigned j=0;j<sizeof words/sizeof words[0];++j) {
        for (unsigned i=0;i<100;++i)
            ledger_sample(&s,++now,(uint8_t)words[j]);
        output(line,wire_status(line,sizeof line,&s));
    }
}
