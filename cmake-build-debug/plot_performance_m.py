import pandas as pd
import matplotlib.pyplot as plt
import os

try:
    plt.rcParams['font.sans-serif'] = ['SimHei', 'Microsoft YaHei', 'DejaVu Sans', 'Arial Unicode MS']
    plt.rcParams['axes.unicode_minus'] = False
except:
    pass

def plot_performance_m():
    try:
        if not os.path.exists('performance.csv'):
            print("错误：找不到 performance.csv")
            return

        df = pd.read_csv('performance.csv')

        # 核心改动：按照 M 进行分组求平均
        df_mean = df.groupby('M').mean().reset_index()

        # 提取固定的 N 用于图表标题
        fixed_n = df['N'].iloc[0]

        plt.figure(figsize=(14, 9))

        # 1. 链表 (蓝色)：时间应该随着 M 线性上升
        plt.plot(df_mean['M'], df_mean['List_Time'], marker='o', linewidth=2.5,
                 label='单向循环链表 ($O(N \cdot M)$)', color='#1f77b4')

        # 2. 物理顺序表 (橙色)：时间对 M 免疫，应该是一条高高的平线
        plt.plot(df_mean['M'], df_mean['ArrayBasic_Time'], marker='s', linewidth=2.5,
                 label='物理顺序表 (强制 $O(N^2)$)', color='#ff7f0e')

        # 3. 标记数组优化 (绿色)：受 M 影响极小
        plt.plot(df_mean['M'], df_mean['ArrayOpt_Time'], marker='^', linewidth=2.5,
                 label='标记优化数组 (伪 $O(N \log N)$)', color='#2ca02c')

        # 4. 线段树 (红色)：真正的王者，死死贴住 X 轴
        plt.plot(df_mean['M'], df_mean['Tree_Time'], marker='D', linewidth=2.5,
                 label='线段树 (真 $O(N \log N)$)', color='#d62728')

        plt.title(f'密码规模 M 对四大算法的影响 (固定数据规模 N={fixed_n})', fontsize=18, fontweight='bold')

        # 核心改动：X轴变为 M
        plt.xlabel('密码规模 M', fontsize=14)
        plt.ylabel('时间 / 秒', fontsize=14)

        plt.grid(True, linestyle='--', alpha=0.6)
        plt.legend(fontsize=12, loc='upper left')
        plt.tight_layout()

        plt.savefig('performance_M_impact.png', dpi=300, bbox_inches='tight')
        print("✅ 密码规模影响图已成功保存为 performance_M_impact.png")
        plt.close()

    except Exception as e:
        print(f"❌ 绘图失败: {str(e)}")

if __name__ == "__main__":
    plot_performance_m()