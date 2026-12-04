/* Author: jayis1. Synthetic fixture emitted by the real production encoder. */
#include "engine.h"
#include "wire.h"
#include <assert.h>
#include <stdio.h>
static void send(const char *p,size_t n) { assert(n); assert(fwrite(p,1,n,stdout)==n); }
int main(int argc, char **argv)
{
    Ledger s; ledger_init(&s); char out[768];
    send(out,wire_boot(out,sizeof out,42));
    send(out,wire_policy(out,sizeof out));
    if (argc>1) {
        for(unsigned j=0;j<100;++j) ledger_sample(&s,s.now+1,15);
        if(argv[1][0]=='h') s.observed=UINT32_MAX;
        send(out,wire_status(out,sizeof out,&s));
        ledger_sample(&s,s.now+(argv[1][0]=='h'?1:5),15);
        send(out,wire_status(out,sizeof out,&s));
        for(unsigned j=0;j<3;++j) ledger_sample(&s,s.now+1,15);
        send(out,wire_status(out,sizeof out,&s));
        return 0;
    }
    /* Idle, one-sided wait, cycle, resolved, repeated cycle. */
    unsigned masks[]={0,6,15,15,15,7,3,15,15,0,9,15,0};
    for(unsigned i=0;i<sizeof masks/sizeof masks[0];++i) {
        for(unsigned j=0;j<100;++j) ledger_sample(&s,s.now+1,(uint8_t)masks[i]);
        send(out,wire_status(out,sizeof out,&s));
    }
}
