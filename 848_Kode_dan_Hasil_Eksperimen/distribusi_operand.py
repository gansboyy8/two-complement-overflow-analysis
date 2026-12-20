"""Exact weighted counts (no random sampling). Python 3 standard library."""
import csv, sys
def counts(n, op, scenario):
    m=1<<(n-1); values=range(-m,m)
    def weight(x):
        if scenario=='seragam': return 1
        if scenario=='pusat': return 4 if -m//4 <= x < m//4 else 1
        if scenario=='positif': return 4 if x>=0 else 1
        raise ValueError(scenario)
    prefix=[0]
    for x in values: prefix.append(prefix[-1]+weight(x))
    def interval(lo,hi):
        lo=max(lo,-m); hi=min(hi,m-1)
        return prefix[hi+m+1]-prefix[lo+m] if lo<=hi else 0
    low=high=0
    for a in values:
        if op=='add':
            low+=weight(a)*interval(-m,-m-a-1)
            high+=weight(a)*interval(m-a,m-1)
        else:
            low+=weight(a)*interval(a+m+1,m-1)
            high+=weight(a)*interval(-m,a-m)
    total=prefix[-1]**2
    if n<=8: # independent brute-force cross-check
        L=H=0
        for a in values:
            for b in values:
                t=a+b if op=='add' else a-b
                z=weight(a)*weight(b)
                L+=z*(t < -m); H+=z*(t >= m)
        assert (low,high)==(L,H)
    return total,low,total-low-high,high
w=csv.writer(sys.stdout,lineterminator='\n')
w.writerow(['n','operation','scenario','weight_total','below','within','above','below_pct','above_pct','overflow_pct'])
for n in (4,8,16):
    for op in ('add','sub'):
        for scenario in ('seragam','pusat','positif'):
            t,l,i,h=counts(n,op,scenario)
            w.writerow([n,op,scenario,t,l,i,h,100*l/t,100*h/t,100*(l+h)/t])
