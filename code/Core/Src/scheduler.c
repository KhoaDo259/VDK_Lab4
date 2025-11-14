#include "scheduler.h"
#include <stddef.h> // Thêm thư viện này để sử dụng NULL

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t newTaskID = 0;
static uint32_t count_SCH_Update = 0;

// Hàm nội bộ (static) để lấy ID tác vụ mới
static uint32_t Get_New_Task_ID(void);

/**
 * @brief Khởi tạo bộ lập lịch.
 * Xóa tất cả các tác vụ và reset lại bộ đếm ID.
 */
void SCH_Init(void)
{
	for (int i = 0; i < SCH_MAX_TASKS; i++)
	{
		SCH_Delete_Task(SCH_tasks_G[i].TaskID);
	}
	newTaskID = 0; // Reset lại ID
}

/**
 * @brief Cập nhật bộ lập lịch, được gọi bởi ngắt Timer (ISR).
 * Chỉ kiểm tra tác vụ đầu tiên (độ phức tạp O(1)).
 * Đây là lựa chọn thiết kế để giữ ISR chạy nhanh nhất có thể.
 */
void SCH_Update(void)
{
	count_SCH_Update++; // Tăng biến đếm (debug)

	// Kiểm tra xem có tác vụ ở vị trí đầu tiên (đang chờ) không
	if (SCH_tasks_G[0].pTask != NULL && SCH_tasks_G[0].RunMe == 0)
	{
		// Nếu còn thời gian trễ, giảm đi 1
		if(SCH_tasks_G[0].Delay > 0)
		{
			SCH_tasks_G[0].Delay--;
		}

		// Nếu hết thời gian trễ, đặt cờ RunMe để báo cho vòng lặp chính
		if (SCH_tasks_G[0].Delay == 0)
		{
			SCH_tasks_G[0].RunMe = 1;
		}
	}
}

/**
 * @brief Thêm một tác vụ mới vào danh sách (đã sắp xếp).
 * Tác vụ được chèn vào đúng vị trí dựa trên 'DELAY'.
 * @param pFunction Con trỏ hàm của tác vụ.
 * @param DELAY Thời gian trễ (tính bằng tick) trước khi chạy lần đầu.
 * @param PERIOD Chu kỳ lặp lại (tính bằng tick). Đặt là 0 nếu chỉ chạy 1 lần.
 * @return TaskID của tác vụ mới, hoặc NO_TASK_ID (0) nếu không thể thêm (đầy).
 */
uint32_t SCH_Add_Task(void (* pFunction)(), uint32_t DELAY, uint32_t PERIOD)
{
	// DELAY = DELAY / TICK; // (Có thể dùng để chuyển đổi ms sang tick)
	// PERIOD = PERIOD / TICK; // (Có thể dùng để chuyển đổi ms sang tick)

	uint8_t newTaskIndex = 0;
	uint32_t sumDelay = 0;
	uint32_t newDelay = 0;

	for(newTaskIndex = 0; newTaskIndex < SCH_MAX_TASKS; newTaskIndex++)
	{
		// Tính tổng thời gian trễ (Delay) tích lũy
		sumDelay = sumDelay + SCH_tasks_G[newTaskIndex].Delay;

		// 1. Tìm thấy vị trí để chèn (trước task hiện tại)
		if(sumDelay > DELAY)
		{
			// Tính toán Delay tương đối cho task mới
			newDelay = DELAY - (sumDelay - SCH_tasks_G[newTaskIndex].Delay);

			// Cập nhật Delay cho task bị đẩy lùi (task hiện tại)
			SCH_tasks_G[newTaskIndex].Delay = sumDelay - DELAY;

			// Dịch chuyển tất cả các task phía sau lên 1 vị trí (O(N) tốn kém)
			for(uint8_t i = SCH_MAX_TASKS - 1; i > newTaskIndex; i--)
			{
				SCH_tasks_G[i].pTask   = SCH_tasks_G[i - 1].pTask;
				SCH_tasks_G[i].Period  = SCH_tasks_G[i - 1].Period;
				SCH_tasks_G[i].Delay   = SCH_tasks_G[i - 1].Delay;
				SCH_tasks_G[i].TaskID  = SCH_tasks_G[i - 1].TaskID;
				SCH_tasks_G[i].RunMe   = SCH_tasks_G[i - 1].RunMe;
			}

			// Chèn task mới vào vị trí 'newTaskIndex'
			SCH_tasks_G[newTaskIndex].pTask   = pFunction;
			SCH_tasks_G[newTaskIndex].Delay   = newDelay;
			SCH_tasks_G[newTaskIndex].Period  = PERIOD;
			SCH_tasks_G[newTaskIndex].TaskID  = Get_New_Task_ID();

			if(SCH_tasks_G[newTaskIndex].Delay == 0)
			{
				SCH_tasks_G[newTaskIndex].RunMe = 1;
			}
			else
			{
				SCH_tasks_G[newTaskIndex].RunMe = 0;
			}

			return SCH_tasks_G[newTaskIndex].TaskID;
		}
		else
		{
			// 2. Tìm thấy một khe cắm trống (cuối danh sách hoặc mảng rỗng)
			if(SCH_tasks_G[newTaskIndex].pTask == NULL) // Sử dụng NULL thay vì 0x0000
			{
				SCH_tasks_G[newTaskIndex].pTask   = pFunction;
				// Gán Delay tương đối (Delay thật - tổng delay các task trước)
				SCH_tasks_G[newTaskIndex].Delay   = DELAY - sumDelay;
				SCH_tasks_G[newTaskIndex].Period  = PERIOD;
				SCH_tasks_G[newTaskIndex].TaskID  = Get_New_Task_ID();

				if(SCH_tasks_G[newTaskIndex].Delay == 0)
				{
					SCH_tasks_G[newTaskIndex].RunMe = 1;
				}
				else
				{
					SCH_tasks_G[newTaskIndex].RunMe = 0;
				}

				return SCH_tasks_G[newTaskIndex].TaskID;
			}
		}
	}

	// Nếu vòng lặp chạy hết mà không thêm được (mảng đã đầy)
	return NO_TASK_ID; // Trả về 0 (ID không hợp lệ)
}

/**
 * @brief Xóa một tác vụ khỏi bộ lập lịch.
 * @param taskID ID của tác vụ cần xóa.
 * @return 1 nếu xóa thành công, 0 nếu không tìm thấy TaskID.
 */
uint8_t SCH_Delete_Task(uint32_t taskID)
{
	uint8_t Return_code = 0;
	uint8_t taskIndex;
	uint8_t j;

	// Chỉ xóa nếu ID hợp lệ (khác 0)
	if(taskID != NO_TASK_ID)
	{
		// Tìm taskID trong mảng
		for(taskIndex = 0; taskIndex < SCH_MAX_TASKS; taskIndex++)
		{
			// Đã tìm thấy task cần xóa tại vị trí 'taskIndex'
			if(SCH_tasks_G[taskIndex].TaskID == taskID)
			{
				Return_code = 1; // Đánh dấu xóa thành công

				// Nếu đây không phải là task cuối cùng trong danh sách
				if(taskIndex != 0 && taskIndex < SCH_MAX_TASKS - 1)
				{
					// Nếu có một task ngay sau nó
					if(SCH_tasks_G[taskIndex + 1].pTask != NULL) // Sử dụng NULL
					{
						// Cộng dồn Delay của task bị xóa vào task tiếp theo
						// để đảm bảo task tiếp theo vẫn chạy đúng thời điểm
						SCH_tasks_G[taskIndex + 1].Delay += SCH_tasks_G[taskIndex].Delay;
					}
				}

				// Dịch chuyển các task phía sau lên để lấp chỗ trống (O(N) tốn kém)
				for(j = taskIndex; j < SCH_MAX_TASKS - 1; j++)
				{
					SCH_tasks_G[j].pTask   = SCH_tasks_G[j + 1].pTask;
					SCH_tasks_G[j].Period  = SCH_tasks_G[j + 1].Period;
					SCH_tasks_G[j].Delay   = SCH_tasks_G[j + 1].Delay;
					SCH_tasks_G[j].RunMe   = SCH_tasks_G[j + 1].RunMe;
					SCH_tasks_G[j].TaskID  = SCH_tasks_G[j + 1].TaskID;
				}

				// Xóa thông tin của task cuối cùng (sau khi đã dịch)
				SCH_tasks_G[j].pTask   = NULL; // Sử dụng NULL
				SCH_tasks_G[j].Period  = 0;
				SCH_tasks_G[j].Delay   = 0;
				SCH_tasks_G[j].RunMe   = 0;
				SCH_tasks_G[j].TaskID  = NO_TASK_ID; // Sử dụng NO_TASK_ID

				return Return_code; // Trả về 1 (Thành công)
			}
		}
	}

	return Return_code; // Trả về 0 (Lỗi, không tìm thấy ID)
}

/**
 * @brief Thực thi các tác vụ đã sẵn sàng.
 * Được gọi trong vòng lặp while(1) của main.
 * Hàm này chỉ chạy task đầu tiên nếu cờ RunMe được bật.
 */
void SCH_Dispatch_Tasks(void)
{
	// Kiểm tra xem task đầu tiên có cờ RunMe không
	if(SCH_tasks_G[0].RunMe > 0)
	{
		(*SCH_tasks_G[0].pTask)(); // Chạy tác vụ

		SCH_tasks_G[0].RunMe = 0; // Xóa cờ RunMe

		// Lưu lại thông tin task này trước khi xóa
		sTask temtask = SCH_tasks_G[0];

		// Xóa task khỏi đầu danh sách (tốn O(N))
		SCH_Delete_Task(temtask.TaskID);

		// Nếu task này là định kỳ (Period != 0)
		if (temtask.Period != 0)
		{
			// Thêm lại vào danh sách với Delay = Period (tốn O(N))
			SCH_Add_Task(temtask.pTask, temtask.Period, temtask.Period);
		}
	}
}

/**
 * @brief Lấy một TaskID mới (nội bộ).
 * Đảm bảo ID không bao giờ là NO_TASK_ID (thường là 0).
 * @return Một TaskID duy nhất.
 */
static uint32_t Get_New_Task_ID(void)
{
	newTaskID++; // Tăng ID

	// Nếu ID bị tràn và quay về 0 (NO_TASK_ID)
	if(newTaskID == NO_TASK_ID)
	{
		newTaskID++; // Bỏ qua giá trị 0 và tăng lên 1
	}
	return newTaskID;
}
