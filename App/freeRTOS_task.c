#include "freeRTOS_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "task.h"
#include "led.h"
#include "key.h"


TaskHandle_t task11_handle = NULL;
TaskHandle_t task12_handle = NULL;
TaskHandle_t task13_handle = NULL;

TaskHandle_t task21_handle = NULL;
TaskHandle_t task22_handle = NULL;
TaskHandle_t task23_handle = NULL;

TaskHandle_t task31_handle = NULL;
TaskHandle_t task32_handle = NULL;
TaskHandle_t task33_handle = NULL;


//================================================动态任务的创建和删除=================================//
void task11(void *params){
    while(1){
        LED1 = !LED1;
        //vTaskDelay(500);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
void task12(void *params){
    while(1){
        LED2 = !LED2;
        vTaskDelay(500);
    }
}
void task13(void *params){
    u8 res;
    while(1){
        res = key_scan(0);
        if(res==1 && task11_handle != NULL){
            //删除任务
            vTaskDelete(task11_handle);
            task11_handle = NULL; //将删除的任务的句柄置空
            printf("delete task11 \n");
        }
    }
}

void dynamic_task_handle(void* params){ // 临时工创建三个主任务
    /*
    - **task11**：实现 LED1 每 500ms 闪烁一次。
    - **task12**：实现 LED2 每 500ms 闪烁一次。
    - **task13**：判断按键 KEY1 是否按下，按下则删除 task11。
    */
    taskENTER_CRITICAL();//进入临界区（关中断）
    xTaskCreate(task11,"task11",128,NULL,2,&task11_handle);
    xTaskCreate(task12,"task12",128,NULL,2,&task12_handle);
    xTaskCreate(task13,"task13",128,NULL,2,&task13_handle);
    taskEXIT_CRITICAL();// 退出临界区（开中断）
    vTaskDelete(NULL);


}
void dynamic_task(void){
    //创建任务
    xTaskCreate(dynamic_task_handle,"dynamic_task_handle",128,NULL,2,NULL);
    //参数1：函数指针 - 传函数名会退化成函数指针
    //参数2：任务名字
    //参数3：分配给当前任务的栈空间大小。单位是Word字（1个字=4个字节）  128*4个字节512字节（1KB）
    //参数4：传递给当前任务的参数，如果没有就为NULL
    //参数5：任务优先级（数值越大，优先级越高） - NVIC中断优先级（数值越大，优先级越低）
    //参数6：任务句柄（任务ID-唯一标识（删除，挂起和恢复）），NULL-节省句柄空间（创建完主任务之后就会自杀）
}



//================================================任务的挂起和恢复=================================//
void task21(void* params){
    while(1){
        LED1 = !LED1;
        //vTaskDelay(500);
        vTaskDelay(pdMS_TO_TICKS(500));
        printf("task21 run... \r\n");
        /*
        #define taskSCHEDULER_SUSPENDED      ( ( BaseType_t ) 0 )
        #define taskSCHEDULER_NOT_STARTED    ( ( BaseType_t ) 1 )
        #define taskSCHEDULER_RUNNING        ( ( BaseType_t ) 2 )
        */
    }
}
void task22(void* params){
    while(1){
        LED2 = !LED2;
        //vTaskDelay(500);
        vTaskDelay(pdMS_TO_TICKS(500));
        printf("task22 run... \r\n");
    }
}
char task_info[500]; // 用于存储 vTaskList 生成的状态表
void task23(void* params){
    // - 按下 KEY1：挂起 Task21
    // - 按下 KEY2：恢复 Task21
    // - 按下 KEY3：挂起任务调度器
    // - 按下 KEY4：恢复任务调度器，并打印所有任务状态。
    u8 res;
    while(1){
        res = key_scan(0);
        if(res==1 && task21_handle != NULL){
            //如果是第1颗按键并且任务句柄不为空就挂起任务
            vTaskSuspend(task21_handle);
            printf("suspend task21 \n");
        }else if(res==2 && task21_handle != NULL){
            //如果是第2颗按键并且任务句柄不为空就唤醒任务
            vTaskResume(task21_handle);
            printf("resume task21 \n");
        }else if(res==3){
            //挂起所有
            vTaskSuspendAll();
            printf("suspend all \n");
        }else if(res==4){
            //恢复所有
            xTaskResumeAll();
            printf("resume all \n");
        }
    }

}
void suspend_resume_task_handle(void* params){
    taskENTER_CRITICAL();//进入临界区（关中断）
    xTaskCreate(task21,"task21",128,NULL,4,&task21_handle);
    xTaskCreate(task22,"task22",128,NULL,3,&task22_handle);
    xTaskCreate(task23,"task23",128,NULL,2,&task23_handle);
    taskEXIT_CRITICAL();// 退出临界区（开中断）
    vTaskDelete(NULL);
}
void task_suspend_resume(void){
     xTaskCreate(suspend_resume_task_handle,"suspend_resume_task_handle",128,NULL,2,NULL); // 请了一个临时工
}

//================================================打印任务状态=================================//
void task31(void* params){
    while(1){
        LED1 = !LED1;
        //vTaskDelay(500);
        vTaskDelay(pdMS_TO_TICKS(500));
        printf("uxTaskPriorityGet(): %d \r\n",uxTaskPriorityGet(task31_handle));
        printf("xTaskGetSchedulerState(): %d \r\n",xTaskGetSchedulerState());
        printf("uxTaskGetStackHighWaterMark(): %d \r\n",uxTaskGetStackHighWaterMark(task31_handle));
        //printf("task31 run... \r\n");
        /*
        #define taskSCHEDULER_SUSPENDED      ( ( BaseType_t ) 0 )
        #define taskSCHEDULER_NOT_STARTED    ( ( BaseType_t ) 1 )
        #define taskSCHEDULER_RUNNING        ( ( BaseType_t ) 2 )
        */
    }
}
void task32(void* params){
    while(1){
        LED2 = !LED2;
        //vTaskDelay(500);
        vTaskDelay(pdMS_TO_TICKS(500));
        //printf("task32 run... \r\n");
    }
}
char task_info[500]; // 用于存储 vTaskList 生成的状态表
void task33(void* params){
    // - 按下 KEY1：挂起 Task31
    // - 按下 KEY2：恢复 Task31
    // - 按下 KEY3：挂起任务调度器
    // - 按下 KEY4：恢复任务调度器，并打印所有任务状态。
    u8 res;
    while(1){
        res = key_scan(0);
        if(res==1 && task31_handle != NULL){
            //如果是第1颗按键并且任务句柄不为空就挂起任务
            vTaskSuspend(task31_handle);
            printf("suspend task31 \n");
        }else if(res==2 && task31_handle != NULL){
            //如果是第2颗按键并且任务句柄不为空就唤醒任务
            vTaskResume(task31_handle);
            printf("resume task31 \n");
        }else if(res==3){
            //挂起所有
            vTaskSuspendAll();
            printf("suspend all \n");
        }else if(res==4){
            //恢复所有
            xTaskResumeAll();
            printf("resume all \n");
        }
        // 【精简方案】：仅在按键按下时（res != 0）打印一次状态
        if (res != 0) {
            vTaskList(task_info); 
            printf("--- Task State ---\r\n%s\r\n", task_info);
        }
    }

}
void create_print_task_state(void* params){
    taskENTER_CRITICAL();//进入临界区（关中断）
    xTaskCreate(task31,"task31",128,NULL,4,&task31_handle);
    xTaskCreate(task32,"task32",128,NULL,3,&task32_handle);
    xTaskCreate(task33,"task33",128,NULL,2,&task33_handle);
    taskEXIT_CRITICAL();// 退出临界区（开中断）
    vTaskDelete(NULL);
}
void print_task_state(void){
     xTaskCreate(create_print_task_state,"create_print_task_state",128,NULL,2,NULL); // 请了一个临时工
}
