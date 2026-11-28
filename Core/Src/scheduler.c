#include "scheduler.h"
#include "main.h"
#include <string.h>

static sTask    SCH_tasks_G[SCH_MAX_TASKS];
static uint8_t  SCH_count    = 0;
static uint32_t next_task_id = 0;

static inline uint32_t SCH_Lock(void) {
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

static inline void SCH_Unlock(uint32_t primask) {
    __set_PRIMASK(primask);
}

static uint32_t Get_New_Task_ID(void) {
    next_task_id++;
    if (next_task_id == NO_TASK_ID) {
        next_task_id = 1;
    }
    return next_task_id;
}

static uint32_t Insert(void (*pF)(void), uint32_t delay, uint32_t period, uint32_t id) {
    uint32_t m = SCH_Lock();

    if (SCH_count >= SCH_MAX_TASKS || pF == NULL) {
        SCH_Unlock(m);
        return NO_TASK_ID;
    }

    uint8_t  index = 0;
    uint32_t sum = 0;

    while (index < SCH_count && (sum + SCH_tasks_G[index].Delay) <= delay) {
        sum += SCH_tasks_G[index].Delay;
        index++;
    }

    for (uint8_t i = SCH_count; i > index; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];
    }

    sTask *t  = &SCH_tasks_G[index];
    t->pTask  = pF;
    t->Delay  = delay - sum;
    t->Period = period;
    t->TaskID = id;
    t->RunMe  = (index == 0 && t->Delay == 0) ? 1 : 0;

    if (index < SCH_count) {
        SCH_tasks_G[index + 1].Delay -= t->Delay;
    }

    SCH_count++;
    SCH_Unlock(m);
    return id;
}

void SCH_Init(void) {
    uint32_t m = SCH_Lock();
    memset(SCH_tasks_G, 0, sizeof(SCH_tasks_G));
    SCH_count    = 0;
    next_task_id = 0;
    SCH_Unlock(m);
}

void SCH_Update(void) {
    if (SCH_count == 0) {
        return;
    }
    if (SCH_tasks_G[0].Delay > 0) {
        SCH_tasks_G[0].Delay--;
    }
    if (SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }
}

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    uint32_t id = Get_New_Task_ID();
    return Insert(pFunction, DELAY, PERIOD, id);
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == NO_TASK_ID) {
        return 0;
    }

    uint32_t m = SCH_Lock();
    uint8_t  found = 0;

    for (uint8_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            if (i + 1 < SCH_count) {
                SCH_tasks_G[i + 1].Delay += SCH_tasks_G[i].Delay;
                if (i == 0 && SCH_tasks_G[i + 1].Delay == 0) {
                    SCH_tasks_G[i + 1].RunMe = 1;
                }
            }

            for (uint8_t j = i; j + 1 < SCH_count; j++) {
                SCH_tasks_G[j] = SCH_tasks_G[j + 1];
            }

            memset(&SCH_tasks_G[SCH_count - 1], 0, sizeof(sTask));
            SCH_count--;
            found = 1;
            break;
        }
    }

    SCH_Unlock(m);
    return found;
}

void SCH_Dispatch_Tasks(void) {
    while (SCH_count > 0 && SCH_tasks_G[0].RunMe > 0) {
        sTask current_task = SCH_tasks_G[0];

        if (current_task.pTask != NULL) {
            current_task.pTask();
        }

        if (SCH_Delete_Task(current_task.TaskID) && current_task.Period > 0) {
            Insert(current_task.pTask, current_task.Period, current_task.Period, current_task.TaskID);
        }
    }
}
