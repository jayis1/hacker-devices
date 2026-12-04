# Author: jayis1. SPDX-License-Identifier: GPL-2.0-only
"""CY1 necessary consistency checks, not authentication or hidden-path proof."""
FIELDS=('now levels valid halted faults gaps missed ready observed starts ends '
        'abandoned cycle_ticks run maximum long_cycles active blocked_a blocked_b tx_fail').split()
COUNTERS=('gaps missed observed starts ends abandoned cycle_ticks maximum long_cycles '
          'blocked_a blocked_b tx_fail').split()
FAULTS=['observed circular wait','persistent qualified circular wait','reserved',
        'sample gap','counter exhaustion','watchdog unavailable']

def validate(s):
    def require(ok):
        if not ok: raise ValueError('Impossible CY1 snapshot')
    require(all(type(s[k]) is int and 0<=s[k]<=0xffffffff for k in FIELDS))
    require(s['levels']<=15 and s['valid']<=15 and not s['faults']&~59)
    require(s['ready']<=1 and s['halted']<=1 and s['active']<=1)
    require(bool(s['halted'])==bool(s['faults']&48))
    require(not s['halted'] or not(s['valid'] or s['ready'] or s['active'] or s['run']))
    if not s['halted']:
        require(s['ready']==(s['valid']==15))
        require(s['active']==(s['valid']==15 and s['levels']==15))
    for key,bit in [('starts',1),('long_cycles',2),('gaps',8)]:
        require(bool(s[key])==bool(s['faults']&bit))
    require(s['starts']==s['ends']+s['abandoned']+s['active'])
    require(s['starts']<=s['cycle_ticks']<=s['observed'])
    require(s['cycle_ticks']<=min(s['blocked_a'],s['blocked_b']))
    require(bool(s['run'])==bool(s['active']) and s['run']<=s['maximum'])
    require(bool(s['maximum'])==bool(s['starts']) and s['maximum']<=s['cycle_ticks'])
    require(not s['starts'] or s['maximum']+s['starts']-1<=s['cycle_ticks'])
    require(s['cycle_ticks']<=s['maximum']*s['starts'])
    require(s['long_cycles']<=s['starts'] and s['long_cycles']*100<=s['cycle_ticks'])
    require(bool(s['long_cycles'])==(s['maximum']>=100))
    require(s['missed']>=s['gaps'] and (s['gaps'] or not s['missed']))
    require(s['abandoned']<=s['gaps']+s['halted'])
    if s['faults']&32:
        require(not any(s[k] for k in COUNTERS if k!='tx_fail'))

def transition(p,s,delta):
    g={k:s[k]-p[k] for k in COUNTERS}
    acquired=delta-g['missed']
    if g['missed']<g['gaps'] or (not g['gaps'] and g['missed']):
        return 'Missed ticks changed without matching acquisition gaps'
    if max(g['observed'],g['blocked_a'],g['blocked_b'])>acquired-g['gaps']:
        return 'Acquisition and gap endpoints exceed elapsed time'
    if g['gaps'] and s['ready'] and acquired<4:
        return 'Post-gap qualification lacks four acquired samples'
    if s['halted'] and not p['halted'] and s['faults']&16:
        semantic=[p[k] for k in COUNTERS if k not in ('tx_fail','maximum')]
        if max(semantic)+delta<=0xffffffff:
            return 'Counter exhaustion impossible within elapsed interval'
    if g['cycle_ticks']>min(g['observed'],g['blocked_a'],g['blocked_b']):
        return 'Cycle exposure lacks matching directed-edge coverage'
    if g['starts']>g['cycle_ticks']:
        return 'New segments lack observed cycle endpoints'
    if g['maximum']>g['cycle_ticks'] or s['run']>p['run']+g['cycle_ticks']:
        return 'Segment length exceeds new cycle exposure'
    if g['long_cycles']>g['starts']+p['active']:
        return 'Persistent segments exceed new or continuing segments'
    if g['abandoned']>g['gaps']+(s['halted'] and not p['halted']):
        return 'Abandonment without gap or terminal transition'
    if p['ready'] and not s['ready'] and not g['gaps'] and not s['halted']:
        return 'Coverage disappeared without continuity loss'
    if not g['gaps'] and not s['halted'] and s['valid']&p['valid']!=p['valid']:
        return 'Qualification disappeared without continuity loss'
    # With no new segments or closure a retained active run is exact, not
    # merely bounded by cumulative totals from older completed segments.
    if p['active'] and not g['starts']:
        final_length=p['run']+g['cycle_ticks']
        if not g['ends'] and not g['abandoned'] and s['run']!=final_length:
            return 'Continuing run lost exposure'
        crossed=int(p['run']<100<=final_length)
        if g['long_cycles']!=crossed:
            return 'Continuing run threshold accounting changed'
    if not g['gaps'] and not s['halted'] and p['ready'] and g['observed']!=delta:
        return 'Continuing qualified acquisition omitted observations'
    return ''
