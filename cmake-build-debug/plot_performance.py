import pandas as pd
import matplotlib.pyplot as plt
import os

# 设置matplotlib支持中文显示（增加更多字体选项）
try:
    plt.rcParams['font.sans-serif'] = ['SimHei', 'Microsoft YaHei', 'DejaVu Sans', 'Arial Unicode MS']
    plt.rcParams['axes.unicode_minus'] = False
except:
    pass

def plot_performance():
    """
    读取performance.csv文件并绘制性能对比图（支持多组求平均与散点显示）
    """
    try:
        if not os.path.exists('performance.csv'):
            print("错误：找不到 performance.csv 文件")
            return

        df = pd.read_csv('performance.csv')

        required_columns = ['N', 'M', 'LinkedList_Time_s', 'Array_Time_s']
        for col in required_columns:
            if col not in df.columns:
                print(f"错误：CSV文件中缺少列 '{col}'")
                return

        if df.empty:
            print("错误：CSV文件为空")
            return

        # ================= 核心修改部分 =================
        # 根据 N 进行分组，求出每个 N 对应的 5 次测试的平均时间
        df_mean = df.groupby('N').mean().reset_index()

        plt.figure(figsize=(12, 8))

        # 1. 先画出原始数据的散点图（带有透明度，展示真实数据波动）
        plt.scatter(df['N'], df['LinkedList_Time_s'], color='#1f77b4', alpha=0.2, s=30)
        plt.scatter(df['N'], df['Array_Time_s'], color='#ff7f0e', alpha=0.2, s=30)

        # 2. 画出平均值的平滑折线图
        plt.plot(df_mean['N'], df_mean['LinkedList_Time_s'],
                 marker='o', linestyle='-', linewidth=2,
                 label='单向循环链表 (平均趋势)', markersize=6, color='#1f77b4')

        plt.plot(df_mean['N'], df_mean['Array_Time_s'],
                 marker='s', linestyle='-', linewidth=2,
                 label='顺序表 (平均趋势)', markersize=6, color='#ff7f0e')
        # ================================================

        plt.title('约瑟夫环问题性能对比图 (包含数据波动)', fontsize=16, fontweight='bold')
        plt.xlabel('数据规模 N', fontsize=14)
        plt.ylabel('时间 / 秒', fontsize=14)

        plt.grid(True, linestyle='--', alpha=0.6)
        plt.legend(fontsize=12)
        plt.tight_layout()

        plt.savefig('performance_curve.png', dpi=300, bbox_inches='tight')
        print("✅ 性能曲线图已成功保存为 performance_curve.png")

        # 【重点】注释掉 plt.show()，防止它阻塞 C 语言程序的自动退出
        # plt.show()

        plt.close()

    except Exception as e:
        print(f"❌ 绘图过程中发生错误: {str(e)}")

if __name__ == "__main__":
    plot_performance()