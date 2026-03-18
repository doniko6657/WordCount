#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// 统计字符数函数
long long countCharacters(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("无法打开文件: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    long long count = 0;
    int ch;
    // 逐个读取字符并计数
    while ((ch = fgetc(file)) != EOF) {
        // 空格、水平制表符、换行符均算字符
        count++;
    }

    fclose(file);
    return count;
}

// 统计单词数函数
long long countWords(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("无法打开文件: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    long long count = 0;
    int ch;
    int inWord = 0; // 标记是否处于单词中

    while ((ch = fgetc(file)) != EOF) {
        // 判断是否为单词分隔符（空格、制表符、换行符、逗号）
        if (isspace(ch) || ch == ',') {
            inWord = 0;
        } else if (inWord == 0) {
            // 非分隔符且未处于单词中，视为新单词开始
            inWord = 1;
            count++;
        }
        // 非分隔符且处于单词中，继续计数
    }

    fclose(file);
    return count;
}

int main(int argc, char *argv[]) {
    // 检查输入参数数量
    if (argc != 3) {
        printf("用法: %s [parameter] [input_file_name]\n", argv[0]);
        printf("parameter可选值: -c (统计字符数) 或 -w (统计单词数)\n");
        exit(EXIT_FAILURE);
    }

    const char *param = argv[1];
    const char *filename = argv[2];
    long long result = 0;

    // 根据参数执行对应统计逻辑
    if (param[0] == '-' && param[1] == 'c' && param[2] == '\0') {
        result = countCharacters(filename);
        printf("字符数: %lld\n", result);
    } else if (param[0] == '-' && param[1] == 'w' && param[2] == '\0') {
        result = countWords(filename);
        printf("单词数: %lld\n", result);
    } else {
        printf("无效的参数！\n");
        printf("可用参数: -c (统计字符数) 或 -w (统计单词数)\n");
        exit(EXIT_FAILURE);
    }

    return 0;
}