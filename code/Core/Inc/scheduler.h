#ifndef SCHEDULER_H_
#define SCHEDULER_H_

#include <stdint.h> // Cần thiết cho các kiểu uint32_t, uint8_t

#ifdef __cplusplus
extern "C" {
#endif

// Định nghĩa số lượng tác vụ tối đa mà bộ lập lịch có thể xử lý
// Tệp .c của bạn đã sử dụng nó, nhưng nó chưa được định nghĩa
#define SCH_MAX_TASKS 	20
#define NO_TASK_ID 		0

typedef struct {
	void ( * pTask)(void);
	uint32_t Delay;
	uint32_t Period;
	uint8_t RunMe;
	uint32_t TaskID;
} sTask;
// Nguyên mẫu các hàm công khai
void SCH_Init(void);
void SCH_Update(void);
uint32_t SCH_Add_Task(void (* pFunction)(), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID);
void SCH_Dispatch_Tasks(void);


#ifdef __cplusplus
}
#endif

#endif /* SCHEDULER_H_ */
