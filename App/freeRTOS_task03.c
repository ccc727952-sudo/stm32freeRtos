#include "freeRTOS_task03.h"
#include "FreeRTOS.h"
#include "task.h"
#include "key.h"
#include "event_groups.h"

EventGroupHandle_t event01 = NULL;
#define BIT_0 (1<<0)
#define BIT_1 (1<<1)
//==================1.测试时间标志组=================================
void taskd1(void *params){
    u8 res;
    while(1){
        res = key_scan(0);
        if(res == 1){
            xEventGroupSetBits(event01,BIT_0);//
            printf("<<< set bit 0... \r\n");
        }else if(res == 2){
            xEventGroupSetBits(event01,BIT_1);//把
            printf("<<< set bit 1... \r\n");
        }
        vTaskDelay(20);
    }
}
void taskd2(void *params){
    while(1){
        EventBits_t res = xEventGroupWaitBits(event01,BIT_0|BIT_1,
                                      pdTRUE,pdTRUE,portMAX_DELAY);
        printf("all condition ok: %#x \r\n", res);
    }
}
void event_group_handle(void *params){
    event01 = xEventGroupCreate();
    if(event01!=NULL){
        xTaskCreate(taskd1,"taskd1",128,NULL,3,NULL);
        xTaskCreate(taskd2,"taskd2",128,NULL,2,NULL);
    }
    vTaskDelete(NULL);
}

void test_event_group(void){
    xTaskCreate(event_group_handle,"event_group_handle",128,NULL,2,NULL);
}

//==================2.测试任务通知=================================
void test_notify(void){


}