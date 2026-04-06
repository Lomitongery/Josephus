cmake_minimum_required(VERSION 3.20)
project(JosephusGradientTest C)

set(CMAKE_C_STANDARD 99)

# =======================================================
# 1. N-梯度数据生成器 (独立程序)
# =======================================================
add_executable(DataGenerator
        data_generator.c
)

# =======================================================
# 2. M-梯度数据生成器 (独立程序)
# =======================================================
add_executable(DataGeneratorM
        data_generator_m.c
)

# =======================================================
# 3. 主测试程序 (包含菜单和所有的算法逻辑)
# =======================================================
add_executable(MainTester
        main.c
        josephus_list.c
        advanced_methods.c
        josephus_array.c
)

# 设置编译选项
if(CMAKE_COMPILER_IS_GNUCC OR CMAKE_COMPILER_IS_GNUCXX)
    target_compile_options(DataGenerator PRIVATE -Wall -Wextra -pedantic)
    target_compile_options(DataGeneratorM PRIVATE -Wall -Wextra -pedantic)
    target_compile_options(MainTester PRIVATE -Wall -Wextra -pedantic)
endif()