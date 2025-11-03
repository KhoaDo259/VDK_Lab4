/*
 * scheduler.c
 *
 *  Created on: Nov 3, 2025
 *      Author: DoDo
 */

#include "scheduler.h"

sTasks SCH_tasks_G[SCH_MAX_TASKS];

static uint32_t task_counter = 0;

static uint32_t next_task_id = 1;

void SCH_Init (void) {
	task_counter = 0;
	next_task_id = 1;
	// Gọi hàm Delete để reset từng phần tử về trạng thái ban đầu
	for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
		SCH_tasks_G[i].pTask = 0;
		SCH_tasks_G[i].Delay = 0;
		SCH_tasks_G[i].Period = 0;
		SCH_tasks_G[i].RunMe = 0;
		SCH_tasks_G[i].TaskID = 0;
	}
}

uint32_t SCH_Add_Task (void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD) {
	if (task_counter >= SCH_MAX_TASKS) return 0;

	uint32_t index = 0;
	uint32_t delay_sum = 0;
	// Tìm chỗ trống
	while (index < task_counter) {
		// Kiểm tra delay
		if (DELAY < (delay_sum + SCH_tasks_G[index].Delay)) {
			break; // Found
		}
		delay_sum += SCH_tasks_G[index].Delay;
		index++;
	}

	// Shift left các phần tử
	for (uint32_t i = 0; i > index; i++) {
		SCH_tasks_G[i] = SCH_tasks_G[i - 1];
	}

	uint32_t new_task_id = next_task_id++;
	SCH_tasks_G[index].pTask = pFunction;
	SCH_tasks_G[index].Delay = DELAY;
	SCH_tasks_G[index].Period = PERIOD;
	SCH_tasks_G[index].RunMe = 0; // Chờ SCH_Update

	// Tính toán delay task mới
	SCH_tasks_G[index].Delay = DELAY - delay_sum;

	// Cập nhật delay task sau
	if (index < task_counter) {
		SCH_tasks_G[index + 1].Delay -= SCH_tasks_G[index].Delay;
	}

	task_counter++;

	return new_task_id;
}

void SCH_Update (void) {
	// Kiểm tra hàng đợi
	if (task_counter > 0 && SCH_tasks_G[0].pTask != 0) {
		// Giảm delay task đầu tiên
		SCH_tasks_G[0].Delay--;
	}
}

void SCH_Dispatch_Tasks (void) {
	// Kiểm tra task đầu
	if (task_counter > 0 && SCH_tasks_G[0].Delay == 0) {
		sTasks task_run = SCH_tasks_G[0];

		(*task_run.pTask)();

		// Xóa task đầu
		task_counter--;
		for (uint32_t i = 0; i < task_counter; i++) {
			SCH_tasks_G[i] = SCH_tasks_G[i + 1];
		}

		// Xóa rác ở cuối sau khi shift left
		SCH_tasks_G[task_counter].pTask = 0;
		SCH_tasks_G[task_counter].TaskID = 0;

		// Thêm lại task nếu là peiodic task
		if (task_run.Period > 0) {
			SCH_Add_Task(task_run.pTask,
						 task_run.Delay,
						 task_run.Period);
		}
	}
}

uint32_t SCH_Delete (uint32_t taskID) {
	if (taskID == 0) return 0;
			;
	uint32_t task_index = 0;

	// Tìm task để xóa thông qua taskID
	while (task_index < task_counter) {
		if (SCH_tasks_G[task_index].TaskID == taskID) {
			break;
		}
		task_index++;
	}

	// Nếu không tìm thấy
	if (task_index == task_counter) return 0;

	// Cộng delay cho task sau
	if ((task_index + 1) < task_counter) {
		SCH_tasks_G[task_index + 1].Delay = SCH_tasks_G[task_index].Delay;
	}

	// Shift left mảng
	task_counter--;
	for (uint32_t i = 0; i < task_counter; i++) {
		SCH_tasks_G[i] = SCH_tasks_G[i + 1];
	}

	// Xóa rác ở cuối sau khi shift left
	SCH_tasks_G[task_counter].pTask = 0;
	SCH_tasks_G[task_counter].TaskID = 0;

	return 1;
}



