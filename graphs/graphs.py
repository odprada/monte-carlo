import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

CORES = 4

GRAPH_DIR = Path(__file__).resolve().parent
RESULTS = GRAPH_DIR.parent / "results.csv"   # columns: N,p,result,time
df = pd.read_csv(RESULTS)

df = (df.groupby(['N', 'p'], as_index=False)
        .agg(time=('time', 'mean'), result=('result', 'mean'))
        .sort_values(['N', 'p'])
        .reset_index(drop=True))

t1 = df[df['p'] == 1].set_index('N')['time']
df['Ts'] = df['N'].map(t1)
df['speedup'] = df['Ts'] / df['time']
df['efficiency'] = df['speedup'] / df['p']

p_vals = sorted(df['p'].unique())
capped = [min(p, CORES) for p in p_vals]

fig, (ax_speedup, ax_eff) = plt.subplots(1, 2, figsize=(12, 4.5))

for n, group in df.groupby('N'):
    ax_speedup.plot(group['p'], group['speedup'], marker='o', label=f"N={n}")
    ax_eff.plot(group['p'], group['efficiency'], marker='o', label=f"N={n}")

ax_speedup.plot(p_vals, p_vals, 'k--', label='Ideal (p)')
ax_speedup.plot(p_vals, capped, color='gray', linestyle=':', label=f'Ideal ({CORES} cores)')
ax_eff.axhline(1.0, color='k', linestyle='--', label='Ideal')
ax_eff.plot(p_vals, [c / p for c, p in zip(capped, p_vals)],
            color='gray', linestyle=':', label=f'Ideal ({CORES} cores)')

ax_speedup.set_title('Speedup - pthreads + semaphore')
ax_speedup.set_xlabel('p (threads)')
ax_speedup.set_ylabel('Speedup  T(1) / T(p)')
ax_speedup.set_xticks(p_vals)
ax_speedup.grid(True)
ax_speedup.legend()

ax_eff.set_title('Efficiency - pthreads + semaphore')
ax_eff.set_xlabel('p (threads)')
ax_eff.set_ylabel('Efficiency  speedup / p')
ax_eff.set_xticks(p_vals)
ax_eff.grid(True)
ax_eff.legend()

plt.tight_layout()
plt.savefig(GRAPH_DIR / "speedup_efficiency.png", dpi=150)
plt.show()