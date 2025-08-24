#include <stdlib.h>
#include <tchar.h>
#include <stdio.h>
#include <math.h>

int main() {
    while (1)
    {

    
        double f_MHz;          // 晶振频率 MHz
        unsigned int T_div;    // 内核分频 (1/6/12)
        double delay_time;     // 延时时间
        char unit;             // 单位 m/ms 或 u/us
        char func_name[50];    // 延时函数名称

        printf("=== 8051 延时函数生成器（升级版）===\n");
        printf("请输入晶振频率 (MHz)：");
        scanf_s("%lf", &f_MHz);

        printf("请输入内核分频 T (1, 6, 12)：");
        scanf_s("%u", &T_div);

        printf("请输入延时时间 (数值)：");
        scanf_s("%lf", &delay_time);

        printf("请输入单位 (m=毫秒, u=微秒)：");
        scanf_s(" %c", &unit,1);

        printf("请输入生成的函数名称（例如 Delay100ms）：");
        scanf_s("%s", func_name, (unsigned)_countof(func_name));
   
        unsigned long max_ticks = 65536;           // 单次定时器最大计数
        double factor = (unit == 'm' || unit == 'M') ? (delay_time / 1000.0) : (delay_time / 1e6);
        double total_ticks_d = f_MHz * 1e6 / T_div * factor;
        unsigned long total_ticks = (unsigned long)round(total_ticks_d);

        unsigned long times = total_ticks / max_ticks;
        unsigned long remainder = total_ticks % max_ticks;
        if (remainder > 0) times += 1;

        double tick_time_s = T_div / (f_MHz * 1e6); // 每个 tick 时间 (秒)

        printf("\n// ===== 自动生成的延时函数 =====\n");
        printf("void %s(void) {\n", func_name);
        printf("    unsigned char i;\n");
        printf("    for(i=0; i<%lu; i++) {\n", times);

        for (unsigned long j = 0; j < times; j++) {
            unsigned long this_ticks = (j == times - 1 && remainder > 0) ? remainder : max_ticks;
            int init_value = 65536 - (int)this_ticks;
            unsigned char TH0 = (init_value >> 8) & 0xFF;
            unsigned char TL0 = init_value & 0xFF;

            double this_delay = this_ticks * tick_time_s;
            if (unit == 'm' || unit == 'M') this_delay *= 1000;
            else this_delay *= 1e6;

            printf("        // 第 %lu 次计时: %lu ticks, 实际延时 %.3f %s\n",
                j + 1, this_ticks, this_delay, (unit == 'm' || unit == 'M') ? "ms" : "us");
            printf("        TH0 = 0x%02X;\n", TH0);
            printf("        TL0 = 0x%02X;\n", TL0);
            printf("        TR0 = 1;\n");
            printf("        while(TF0==0);\n");
            printf("        TR0 = 0;\n");
            printf("        TF0 = 0;\n\n");
        }

        printf("    }\n");
        printf("}\n");
        printf("// ===== 函数生成完成 =====\n");

    
    }
	return 0;
}