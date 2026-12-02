# Author: jayis1. SPDX-License-Identifier: GPL-2.0-only
"""PO1 endpoint checks and bounded existence search; not authentication."""
from functools import lru_cache
FIELDS='now levels valid halted faults phase active depth stable observed rounds attempts launched completed rejected gaps missed queued peak use0 use1 use2 use3 met0 met1 met2 met3 tx_fail'.split()
COUNTERS=FIELDS[9:23]+['tx_fail']
FAULTS=['release without partner overlap','orphan release','duplicate allocation','interface/setup ambiguity','acquisition gap','counter exhaustion','watchdog startup']
POLICY=[3,1,5,4,1,1]

def eligible(s):
    return [i for i in range(4) if s['active']&(1<<i) and s['met'+str(i)]]

def queue(s):
    return [(i,s['use'+str(i)]) for i in range(4) if s['active']&(1<<i)]

def validate(s):
    if set(s)!=set(FIELDS) or any(type(v) is not int or not 0<=v<=0xffffffff for v in s.values()):
        raise ValueError('fields or unsigned bounds')
    if s['levels']>15 or s['valid']>15 or s['faults']>127:
        raise ValueError('masks')
    if s['phase']>1 or s['active']>15 or s['stable']>5 or s['halted']>1:
        raise ValueError('state bounds')
    if bool(s['halted'])!=bool(s['faults']) or s['faults']&(s['faults']-1):
        raise ValueError('terminal reason')
    if s['halted'] and s['valid']:
        raise ValueError('halted qualification')
    if not s['halted'] and s['phase'] and s['valid']!=15:
        raise ValueError('baseline qualification')
    # Exhaustion rolls back the speculative increment, leaving its old maximum.
    exhaustible=['observed','rounds','attempts','launched','completed','queued']+['use'+str(i) for i in range(4)]
    if s['faults']==32 and not any(s[k]==0xffffffff for k in exhaustible):
        raise ValueError('exhaustion lacks saturated semantic counter')
    if s['faults']==64 and any(s[k] for k in FIELDS if k not in ('now','halted','faults','tx_fail')):
        raise ValueError('watchdog startup cannot follow acquisition')
    if s['depth']!=s['active'].bit_count():
        raise ValueError('occupancy count')
    tag=s['levels']&3
    if s['faults']==1 and (not s['active']&(1<<tag) or tag in eligible(s)):
        raise ValueError('overlap fault context')
    if s['faults']==2 and s['active']&(1<<tag):
        raise ValueError('orphan context')
    if s['faults']==4 and not s['active']&(1<<tag):
        raise ValueError('duplicate context')
    for i in range(4):
        live=bool(s['active']&(1<<i)); peer=bool(s['active']&(1<<(i^1)))
        met=s['met'+str(i)]; use=s['use'+str(i)]; partner=s['use'+str(i^1)]
        if met>1 or (met and (not live or not partner)):
            raise ValueError('overlap credit ownership')
        if live and peer and not met:
            raise ValueError('live partners must have met')
        if (live and not use) or (use>live and not partner):
            raise ValueError('lifetime requires partner history')
    if not s['depth']<=s['peak']<=4 or bool(s['peak'])!=bool(s['launched']) or s['peak']>s['launched']:
        raise ValueError('peak bounds')
    if (s['queued'] and s['peak']<2) or (s['peak']>1 and s['queued']<s['peak']-1):
        raise ValueError('overlap coverage')
    if sum(s['use'+str(i)] for i in range(4))!=s['launched']:
        raise ValueError('use conservation')
    if s['completed']+s['depth']!=s['launched']:
        raise ValueError('resource conservation')
    if s['rounds']+bool(s['active'])+s['queued']!=s['launched'] or s['rounds']>s['completed']:
        raise ValueError('episode conservation')
    if s['launched']+s['completed']+s['rejected']!=s['attempts']:
        raise ValueError('attempt conservation')
    if (not s['phase'] and s['attempts']) or s['attempts']>2*s['observed']:
        raise ValueError('baseline or observation accounting')
    if s['rejected']>2 or bool(s['rejected'])!=bool(s['faults']&15):
        raise ValueError('rejection finding')
    if s['rejected']==2 and s['faults']!=8:
        raise ValueError('two-edge ambiguity')
    if s['gaps']>1 or bool(s['gaps'])!=bool(s['faults']&16):
        raise ValueError('gap finding')
    if s['missed']<s['gaps'] or (not s['gaps'] and s['missed']):
        raise ValueError('gap accounting')

def transition(a,b,delta):
    if b['phase']<a['phase']:
        return 'Baseline disappeared'
    if not b['halted'] and b['valid']&a['valid']!=a['valid']:
        return 'Qualification disappeared'
    acquired=b['observed']-a['observed']
    if acquired<0 or acquired+b['missed']-a['missed']>delta:
        return 'Acquisition exceeds elapsed time'
    if a['phase'] and not a['halted'] and not b['halted'] and acquired!=delta:
        return 'Missing acquisition in continuing TRACK history'
    if b['attempts']-a['attempts']>2*acquired:
        return 'Operations lack acquired observations'
    additions=tuple(b['use'+str(i)]-a['use'+str(i)] for i in range(4))
    removals=tuple(n+bool(a['active']&(1<<i))-bool(b['active']&(1<<i)) for i,n in enumerate(additions))
    if any(n<0 for n in additions+removals):
        return 'Per-tag lifecycle regression'
    steps=sum(additions)+sum(removals)
    if steps>12:
        return 'More than twelve hidden operations; reconnect or use denser recording'
    old_credit=sum(a['met'+str(i)]<<i for i in range(4))
    goal_credit=sum(b['met'+str(i)]<<i for i in range(4))
    visited=0
    # Existential operation search, not reconstruction of the true ordering.
    # Peak and completed occupancy episodes are part of the search state.
    @lru_cache(maxsize=50000)
    def search(live,credit,adds,drops,rounds,peak):
        nonlocal visited
        visited+=1
        if visited>50000:
            raise ValueError('Search budget exceeded; denser recording required')
        if rounds>b['rounds'] or peak>b['peak']:
            return False
        if not any(adds+drops):
            return (live,credit,rounds,peak)==(b['active'],goal_credit,b['rounds'],b['peak'])
        for i in range(4):
            bit=1<<i; peer=1<<(i^1)
            if adds[i] and not live&bit:
                rest=list(adds); rest[i]-=1
                new_live=live|bit
                new_credit=credit|(bit|peer if live&peer else 0)
                if search(new_live,new_credit,tuple(rest),drops,rounds,max(peak,new_live.bit_count())):
                    return True
            if drops[i] and live&bit and credit&bit:
                rest=list(drops); rest[i]-=1
                new_live=live&~bit
                if search(new_live,credit&~bit,adds,tuple(rest),rounds+(not new_live),peak):
                    return True
        return False
    try:
        if not search(a['active'],old_credit,additions,removals,a['rounds'],a['peak']):
            return 'No paired-overlap operation ordering explains endpoints'
    except ValueError as error:
        return str(error)
    return ''
