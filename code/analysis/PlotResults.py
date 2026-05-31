''' 
To setup on Ubuntu: 
    - sudo apt install python3-pip
    - pip install pandas matplotlib seaborn
Make sure the recently installed packages are in PATH:
    - echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.bashrc
    - source ~/.bashrc
'''

import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import os
import matplotlib.gridspec as gridspec

script_dir = os.path.dirname(os.path.abspath(__file__))
csv_path = os.path.join(script_dir, "algorithms_results.csv")
output_plot_path = os.path.join(script_dir, "comparison_plots.png")

df = pd.read_csv(csv_path)

sns.set_theme(style="whitegrid", palette="pastel")

fig = plt.figure(figsize=(14, 18))
gs = gridspec.GridSpec(4, 1, height_ratios=[4, 1, 4, 1])

# Runtime Comparison
ax1 = fig.add_subplot(gs[0])
sns.barplot(data=df, x="Algorithm", y="Time(ms)", hue="Dataset", errorbar=None, ax=ax1)
ax1.set_title("Runtime Comparison by Algorithm and Dataset")
ax1.tick_params(axis='x', rotation=30)

table_data_runtime = df.pivot_table(index='Dataset', columns='Algorithm', values='Time(ms)', aggfunc='mean').fillna('-')
ax1_table = fig.add_subplot(gs[1])
ax1_table.axis('off')
tbl1 = ax1_table.table(cellText=table_data_runtime.values,
                       colLabels=table_data_runtime.columns,
                       rowLabels=table_data_runtime.index,
                       loc='center',
                       cellLoc='center',
                       colLoc='center')
tbl1.auto_set_font_size(False)
tbl1.set_fontsize(10)
tbl1.scale(1.2, 1.5)


# Accuracy Comparison
ax2 = fig.add_subplot(gs[2])
sns.barplot(data=df, x="Algorithm", y="Accuracy(%)", hue="Dataset", errorbar=None, ax=ax2)
ax2.set_title("Accuracy Comparison by Algorithm and Dataset")
ax2.tick_params(axis='x', rotation=30)

table_data_accuracy = df.pivot_table(index='Dataset', columns='Algorithm', values='Accuracy(%)', aggfunc='mean').fillna('-')
ax2_table = fig.add_subplot(gs[3])
ax2_table.axis('off')
tbl2 = ax2_table.table(cellText=table_data_accuracy.values,
                       colLabels=table_data_accuracy.columns,
                       rowLabels=table_data_accuracy.index,
                       loc='center',
                       cellLoc='center',
                       colLoc='center')
tbl2.auto_set_font_size(False)
tbl2.set_fontsize(10)
tbl2.scale(1.2, 1.5)

plt.tight_layout()
plt.savefig(output_plot_path, bbox_inches='tight')
plt.show()
plt.close()
