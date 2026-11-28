#include "freeRTOS_task04.h"
#include "FreeRTOS.h"
#include "task.h"
#include "key.h"
#include "timers.h"


TimerHandle_t timer1_handle = NULL;
TimerHandle_t timer2_handle = NULL;
//==============1.测试软件定时器=================================
void timer1_handle_content(TimerHandle_t t1){//定时器1的回调函数
    static u32 count = 0;
    printf("[timer1] count: %d \r\n",++count);
}
void timer2_handle_content(TimerHandle_t t2){//定时器2的回调函数
    static u32 count = 0;
    printf("[timer2] count: %d \r\n",++count);
}
void taske1(void *params){
    u8 res;
    while(1){
        res = key_scan(0);
        if(res==1){
            xTimerStart(timer1_handle,portMAX_DELAY);//开启定时器1
            xTimerStart(timer2_handle,portMAX_DELAY);//开启定时器2
        }else if(res==2){
            xTimerStop(timer1_handle,portMAX_DELAY);//关闭定时器1
            xTimerStop(timer2_handle,portMAX_DELAY);//关闭定时器2
        }
        vTaskDelay(20);
    }
}
void timer_handle(void *params){
    timer1_handle = xTimerCreate("timer1",500,pdFALSE,(void *)1,
                                          timer1_handle_content);//创建定时器1一次性
    timer2_handle = xTimerCreate("timer2",1000,pdTRUE,(void *)2,
                                         timer2_handle_content);//创建定时器2周期性
    //timer1_handle_content是定时器1的回调函数                                     
    //timer2_handle_content是定时器2的回调函数
                                        
    //创建任务(开启定时器 + 关闭定时器)
    xTaskCreate(taske1,"taske1",128,NULL,2,NULL);
    //退出
    vTaskDelete(NULL);
}
void test_timer(void){
    xTaskCreate(timer_handle,"timer_handle",128,NULL,2,NULL);
}

//==============2.测试内存管理=================================
void taskf1(void *params){
    u8 *buf=NULL;
    u8 count = 0;
    u8 res;
    while(1){
        res=key_scan(0);
        if(res==1){
            if(buf==NULL){
                buf = pvPortMalloc(40); 
                printf("<<< memory ok... \r\n");
            }else{
                printf("<<< press key2 free... \r\n");
            } 
        }else if(res==2){
            if(buf != NULL){
                //释放内存
                vPortFree(buf);
            }
        }


        if(++count > 50){//每50*20ms=1s打印一次内存大小
            count = 0;
            printf("memory: %d",(int)xPortGetFreeHeapSize());
        }
        vTaskDelay(20);
    }
}
void malloc_handle(void *params){
    //创建任务
    xTaskCreate(taskf1,"taskf1",256,NULL,2,NULL);
    //退出
    vTaskDelete(NULL);
}
void test_malloc(void){
    xTaskCreate(malloc_handle,"malloc_handle",128,NULL,2,NULL);
}
