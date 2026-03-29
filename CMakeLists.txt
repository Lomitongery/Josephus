cmake_minimum_required(VERSION 3.20)
project(JosephusGradientTest C)

set(CMAKE_C_STANDARD 99)

# 数据生成器可执行文件
add_executable(DataGenerator
        data_generator.c
        josephus_list.c
        josephus_array.c
)

# 主测试程序可执行文件
add_executable(MainTester
        main.c
        josephus_list.c
        josephus_array.c
)

# 设置编译选项
if(CMAKE_COMPILER_IS_GNUCC OR CMAKE_COMPILER_IS_GNUCXX)
    target_compile_options(DataGenerator PRIVATE -Wall -Wextra -pedantic)
    target_compile_options(MainTester PRIVATE -Wall -Wextra -pedantic)
endif()