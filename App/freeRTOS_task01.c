#include "freeRTOS_task01.h"
#include "FreeRTOS.h"
#include "task.h"
#include "key.h"
#include "queue.h"

QueueHandle_t queue01 = NULL;
TaskHandle_t taska1_handle = NULL;
TaskHandle_t taska2_handle = NULL;


void taska1(void *params){
    u8 res;
    while(1){
        res=key_scan(0);
        if(res==1||res==2||res==3){
            if(xQueueSendToFront(queue01,&res,0) == pdTRUE){
                printf("<<< add data to queue: %d \r\n",res);
            }else{
                printf("<<< add data to queue failure... \r\n");
            }
        }else if (res==4){
            if(taska2_handle != NULL){
                xTaskNotifyGive(taska2_handle);//通知taska2有数据可处理
            }
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void taska2(void *params){
    while(1){
        ulTaskNotifyTake(pdTRUE,portMAX_DELAY);//等待通知，有通知则执行，没有通知则等待，直到超时
        printf("<<< key4 press... \r\n");
        u8 res;//接收队列中的数据
        while(xQueueReceive(queue01,&res,0) == pdTRUE){//接收队列中的数据
            printf("<<< receive queue data: %d \r\n",res);
        }
    }
}

void test_handle(void *params){
    queue01=xQueueCreate(10,sizeof(u8));
    if(queue01!=NULL){
        xTaskCreate(taska1,"taska1",128,NULL,2,&taska1_handle);
        xTaskCreate(taska2,"taska2",128,NULL,2,&taska2_handle);
    }
    vTaskDelete(NULL);
}


void test_queue(void){
    xTaskCreate(test_handle,"test_handle",128,NULL,2,NULL);
}



