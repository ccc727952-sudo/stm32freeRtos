#ifndef __FREERTOS_TASK_H__
#define __FREERTOS_TASK_H__

#include "stm32f10x.h"

//1.动态任务的创建和删除
void dynamic_task(void);

//2.任务的挂起和恢复
void task_suspend_resume(void);
//打印所有任务状态
void print_task_state(void);

#endif
//__FREERTOS_TASK_H__