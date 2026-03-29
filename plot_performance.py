import pandas as pd
import matplotlib.pyplot as plt
import os

# 设置matplotlib支持中文显示（增加更多字体选项）
try:
    plt.rcParams['font.sans-serif'] = ['SimHei', 'Microsoft YaHei', 'DejaVu Sans', 'Arial Unicode MS']
    plt.rcParams['axes.unicode_minus'] = False
except:
    # 如果中文字体设置失败，使用默认字体
    pass

def plot_performance():
    """
    读取performance.csv文件并绘制性能对比图
    """
    try:
        # 检查文件是否存在
        if not os.path.exists('performance.csv'):
            print("错误：找不到 performance.csv 文件")
            print("请确保先运行批量测试模式生成数据")
            return

        # 读取CSV文件
        df = pd.read_csv('performance.csv')

        # 检查必要的列是否存在
        required_columns = ['N', 'M', 'LinkedList_Time_s', 'Array_Time_s']
        for col in required_columns:
            if col not in df.columns:
                print(f"错误：CSV文件中缺少列 '{col}'")
                print("当前CSV文件的列有:", list(df.columns))
                return

        # 检查数据是否为空
        if df.empty:
            print("错误：CSV文件为空")
            return

        # 创建图表
        plt.figure(figsize=(12, 8))

        # 绘制链表实现的性能曲线
        plt.plot(df['N'], df['LinkedList_Time_s'],
                 marker='o', linestyle='-', linewidth=2,
                 label='单向循环链表', markersize=6)

        # 绘制数组实现的性能曲线
        plt.plot(df['N'], df['Array_Time_s'],
                 marker='s', linestyle='-', linewidth=2,
                 label='顺序表', markersize=6)

        # 设置图表标题和轴标签
        plt.title('约瑟夫环问题性能对比图', fontsize=16, fontweight='bold')
        plt.xlabel('数据规模 N', fontsize=14)
        plt.ylabel('时间 / 秒', fontsize=14)

        # 添加网格
        plt.grid(True, linestyle='--', alpha=0.6)

        # 添加图例
        plt.legend(fontsize=12)

        # 调整布局
        plt.tight_layout()

        # 保存为高分辨率图片
        plt.savefig('performance_curve.png', dpi=300, bbox_inches='tight')

        print("✅ 性能曲线图已成功保存为 performance_curve.png")

        # 显示图表
        plt.show()

        # 关闭图形对象以释放内存
        plt.close()

    except ImportError as e:
        print(f"❌ 缺少必要的Python库: {e}")
        print("请运行以下命令安装:")
        print("pip install matplotlib pandas")
    except FileNotFoundError:
        print("❌ 错误：找不到 performance.csv 文件")
        print("请确保先运行批量测试模式生成数据")
    except Exception as e:
        print(f"❌ 绘图过程中发生错误: {str(e)}")
        import traceback
        traceback.print_exc()

if __name__ == "__main__":
    plot_performance()