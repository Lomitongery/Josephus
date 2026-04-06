import pandas as pd
import matplotlib.pyplot as plt
import os

try:
    plt.rcParams['font.sans-serif'] = ['SimHei', 'Microsoft YaHei', 'DejaVu Sans', 'Arial Unicode MS']
    plt.rcParams['axes.unicode_minus'] = False
except:
    pass

def plot_performance():
    try:
        if not os.path.exists('performance.csv'):
            print("错误：找不到 performance.csv")
            return

        df = pd.read_csv('performance.csv')
        df_mean = df.groupby('N').mean().reset_index() # 或者按 M，看你的测试目的

        plt.figure(figsize=(14, 9)) # 画布调大一点

        # 1. 链表 (蓝色)
        plt.plot(df_mean['N'], df_mean['List_Time'], marker='o', linewidth=2.5,
                 label='单向循环链表 ($O(N \cdot M)$ 或 $O(N)$)', color='#1f77b4')

        # 2. 物理顺序表 (橙色)
        plt.plot(df_mean['N'], df_mean['ArrayBasic_Time'], marker='s', linewidth=2.5,
                 label='物理顺序表 (强制 $O(N^2)$)', color='#ff7f0e')

        # 3. 标记数组优化 (绿色)
        plt.plot(df_mean['N'], df_mean['ArrayOpt_Time'], marker='^', linewidth=2.5,
                 label='标记优化数组 (伪 $O(N \log N)$)', color='#2ca02c')

        # 4. 线段树 (红色)
        plt.plot(df_mean['N'], df_mean['Tree_Time'], marker='D', linewidth=2.5,
                 label='线段树 (真 $O(N \log N)$)', color='#d62728')

        plt.title('四大算法终极性能对决', fontsize=18, fontweight='bold')
        plt.xlabel('数据规模 N', fontsize=14)
        plt.ylabel('时间 / 秒', fontsize=14)

        # 使用对数坐标轴 (如果抛物线太高把下面压平了，可以解开这行注释)
        # plt.yscale('log')

        plt.grid(True, linestyle='--', alpha=0.6)
        plt.legend(fontsize=12, loc='upper left')
        plt.tight_layout()

        plt.savefig('performance_ultimate.png', dpi=300, bbox_inches='tight')
        print("✅ 终极对决图已成功保存为 performance_ultimate.png")
        plt.close()

    except Exception as e:
        print(f"❌ 绘图失败: {str(e)}")

if __name__ == "__main__":
    plot_performance()