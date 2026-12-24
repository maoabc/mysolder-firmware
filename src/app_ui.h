

#ifndef __APP_UI_H_

#define __APP_UI_H_

#include <zephyr/kernel.h>
#include <zephyr/smf.h>

#include "heater_controller.h"

enum event {
	EVT_NEXT,
	EVT_UP,
	EVT_DOWN,
	EVT_OK,
	EVT_BACK,
	EVT_HOME,
	EVT_ENTER_PREVIEW,
	EVT_EMPTY,
};

enum ui_state {
	UI_MAIN,       // 主界面
	UI_PID_TUNING, // 测试用，调节pid
	UI_PREVIEW,    // 启动时提示界面，显示vbus电压
	UI_STATE_COUNT,
};

enum pid_adj {
	ADJ_KP,
	ADJ_KI,
	ADJ_KD,
};



#define EVT_MSGQ_MAX_MSGS 8


struct app {
	struct smf_ctx ctx;
	struct controller *tip_ctrl;
	enum pid_adj p_adj;
	const struct device *port;
	uint32_t last_time; // 记录最后刷新时间

	struct k_msgq evt_msgq;
	char __aligned(4) evt_msgq_buf[EVT_MSGQ_MAX_MSGS * sizeof(uint32_t)];

	int32_t test;
};

void app_init(struct app *app);

void app_send_event(struct app *app, enum event evt);

void app_loop_once(struct app *app);

#endif // __APP_UI_H_
