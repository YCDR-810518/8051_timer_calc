// ticktock_time_8051.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <stdio.h>
#include <math.h>

int main()
{
    while (1)
    {

    
    double f_MHz; //晶振频率参数
	unsigned int T_tock; //8051分频参数（1/6/12T）
	double delay_time; //延时参数
	char unit; //延时单位参数

    printf("=== 8051 定时器初值计算器 ===\n");
    printf("请输入晶振频率 (MHz)：");
    scanf_s("%lf", &f_MHz);

    printf("请输入内核分频 T (1, 6, 12)：");
    scanf_s("%u", &T_tock);

    printf("请输入延时时间 (数值)：");
    scanf_s("%lf", &delay_time);

    printf("请输入单位 (m=毫秒, u=微秒)：");
    scanf_s(" %c", &unit, 1);   // 注意前面有个空格，避免读入换行符

	//====计算计数所需总数====
	double needNum;
    if (unit == 'm' || unit == 'M') { //毫秒
        needNum = (f_MHz * 1e6 / T_tock ) * (delay_time/1000.0);
    }
    else if (unit == 'u' || unit == 'U') { //微秒
        needNum = (f_MHz * 1e6 / T_tock ) * (delay_time/ 1e6);
    }
    else 
    {
        printf("单位输入错误！\n");
        return -1;
	}
	//四舍五入取整
    int total_ticks = (int)round(needNum);
    
    if (total_ticks > 65535) 
    {
        printf("\n[警告] 延时时间过长，超出单次定时器可实现范围！请拆分多次延时。\n");
    }

	int init_value = 65536 - total_ticks; //8051计时器初始位置设定
    // 拆分高/低位
    unsigned char TH0 = (init_value >> 8) & 0xFF; 
    //init_value >> 8 → 把 16 位数右移 8 位，把 高 8 位移到低 8 位的位置
    //&0xFF → 用掩码取最低 8 位（确保只保留 8 位）
    unsigned char TL0 = init_value & 0xFF;
    //&0xFF → 用掩码取最低 8 位（确保只保留 8 位）

     // === 输出结果 ===
    printf("\n=== 计算结果 ===\n");
    printf("目标延时: %.0f %s\n", delay_time, (unit == 'm' || unit == 'M') ? "ms" : "us");
    printf("晶振频率: %.4f MHz\n", f_MHz);
    printf("内核分频: %dT\n", T_tock);
    printf("所需计数: %d\n", total_ticks);
    printf("定时器初值: %d (十六进制: 0x%04X)\n", init_value, init_value);
    printf("TH0 = 0x%02X, TL0 = 0x%02X\n", TH0, TL0);

	}
    return 0;

}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件
