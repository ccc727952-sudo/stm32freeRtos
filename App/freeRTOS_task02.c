#include "freeRTOS_task02.h"
#include "FreeRTOS.h"
#include "task.h"
#include "key.h"
#include "semphr.h"

SemaphoreHandle_t binary01 = NULL;//二值信号量
SemaphoreHandle_t count01 = NULL;//计数值信号量
SemaphoreHandle_t mutex01 = NULL;//互斥信号量

//========================测试信号量-二值==================================
void taskb1(void *params){
    u8 res;
    while(1){
        res = key_scan(0);
        if(res == 1){
            //释放信号量
            if(xSemaphoreGive(binary01)==pdTRUE){
                printf("[taskb1] give semaphore... \r\n");
            }
        }

        vTaskDelay(20);
    }
}

void taskb2(void *params){
    while(1){
        //死等(让出CPU) = 等到信号量
        if(xSemaphoreTake(binary01,portMAX_DELAY)==pdTRUE){
            printf("[taskb2] take semaphore... \r\n");
        }
    }
}

void binary_handle(void *params){
    binary01 = xSemaphoreCreateBinary();
    if(binary01!=NULL){
        xTaskCreate(taskb1,"taskb1",128,NULL,3,NULL);
        xTaskCreate(taskb2,"taskb2",128,NULL,2,NULL);
    }
    vTaskDelete(NULL);
}

void test_binary(void){
    xTaskCreate(binary_handle,"binary_handle",128,NULL,2,NULL);
}

//==========================测试信号量-计数值=================================
void taskc1(void *params){
    u8 res;
    while(1){
        res = key_scan(0);
        if(res == 1){
            //释放信号量,如果释放成功
            if(xSemaphoreGive(count01)==pdTRUE){
                //获取信号量当前计数值 - 打印
                UBaseType_t num = uxSemaphoreGetCount(count01);
                printf("[taskc1] count semaphore: %d \r\n",num);
            }
        }
        vTaskDelay(20);
    }
}
void taskc2(void *params){
    while(1){
        //死等获取信号量（只要有信号量就能获取到）
        if(xSemaphoreTake(count01,portMAX_DELAY) == pdTRUE){
            //获取信号量剩余计数值 
            UBaseType_t num = uxSemaphoreGetCount(count01);
            printf("[taskc2] count semaphore: %d \r\n",num);
            vTaskDelay(pdMS_TO_TICKS(1000)); 
        }
    }
}
void count_handle(void *params){
    //1.创建计数值信号量,容量是100，初始值是0
    count01 = xSemaphoreCreateCounting(100,0);
    //2.创建2个任务（1个任务释放信号量，另外一个任务死等信号量(只要等到一个信号量就会执行)）
    if(count01 != NULL){
        xTaskCreate(taskc1,"taskc1",256,NULL,3,NULL);
        xTaskCreate(taskc2,"taskc2",256,NULL,2,NULL);
    }
    //3.退出
    vTaskDelete(NULL);
}
void test_count(void){
    xTaskCreate(count_handle,"count_handle",128,NULL,2,NULL);
}
//==========================测试信号量-互斥================================
void low(void *params){
    while(1){
        //获取信号量
        xSemaphoreTake(mutex01, portMAX_DELAY); //有1 - 0
        printf("[low] Take Semaphore... \r\n");

        vTaskDelay(2000);// 让出CPU - mid和high苏醒
        //释放信号量之前，获取当前任务的有优先级 = 4
        printf("[Priority - before]: %d \r\n", uxTaskPriorityGet(NULL));
        //释放优先级
        xSemaphoreGive(mutex01); 
        printf("[low] Give Semaphore... \r\n");
        printf("[Priority - after]: %d \r\n", uxTaskPriorityGet(NULL));

    }
}
void mid(void *params){
    vTaskDelay(2000);// 让出CPU
    while(1){
        printf("[mid] run... \r\n");
        vTaskDelay(200);//防止疯狂打印
    }
}
void high(void *params){
    vTaskDelay(2000);//让出CPU
    while(1){
        xSemaphoreTake(mutex01, portMAX_DELAY); // 死等 - 让出CPU
        printf("[high] Take Semaphore... \r\n");
        vTaskDelay(200);//防止疯狂打印
    }
}
void mutex_handle(void *params){
    //1.创建互斥信号量：默认为1可用
    mutex01 = xSemaphoreCreateMutex();
    //2.创建3个任务
    if(mutex01 != NULL){
        xTaskCreate(low,"low",256,NULL,2,NULL);
        xTaskCreate(mid,"mid",256,NULL,3,NULL);
        xTaskCreate(high,"high",256,NULL,4,NULL);
    }
    //3.退出
    vTaskDelete(NULL);
}
void test_mutex(void){
    xTaskCreate(mutex_handle,"mutex_handle",128,NULL,2,NULL);
}
