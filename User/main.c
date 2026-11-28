#include "stm32f10x.h"                  // Device header
#include "system.h"
#include "FreeRTOS.h"
#include "task.h"
#include "key.h"
#include "led.h"
#include "freeRTOS_task.h"
#include "usart1.h"

int main(){
	key_init();
  led_init();
  usart1_init(115200);
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);

	dynamic_task();//创建动态任务
	//task_suspend_resume();//任务挂起和恢复
	//print_task_state();//打印任务状态
	vTaskStartScheduler();//启动任务调度器
	while(1){
		printf("FreeRTOS start error\r\n");
        for(int i=0; i<1000000; i++); 
	}
	return 0;
}
